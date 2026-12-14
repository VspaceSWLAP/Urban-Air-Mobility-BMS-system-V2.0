# Urban Air Mobility BMS — V1.0

**English** | [한국어](README.ko.md)

![MCU](https://img.shields.io/badge/MCU-STM32F405RG-03234B?logo=stmicroelectronics&logoColor=white)
![AFE](https://img.shields.io/badge/AFE-LTC6803-0067B9)
![IDE](https://img.shields.io/badge/IDE-IAR%20EWARM%208.3-E4002B)
![Language](https://img.shields.io/badge/Language-C-A8B9CC?logo=c&logoColor=white)
![CAN](https://img.shields.io/badge/CAN%202.0B-500%20kbps-orange)

Embedded firmware for a **Battery Management System (BMS)** designed for Urban Air Mobility (UAM) electric propulsion battery packs.

Running on an **STM32F405RG**, the firmware reads every cell through addressable **LTC6803** monitor ICs, applies time-qualified protection with hysteresis, estimates state of charge (SOC), drives the main relay and publishes pack status over **CAN**. Every protection threshold can be tuned at runtime from a **UART CLI** and is kept in an external **I²C EEPROM**.

---

## Table of Contents

- [Key Features](#key-features)
- [System Architecture](#system-architecture)
- [Hardware](#hardware)
- [Firmware Overview](#firmware-overview)
- [Protection Logic](#protection-logic)
- [SOC Estimation](#soc-estimation)
- [CAN Protocol](#can-protocol)
- [UART CLI](#uart-cli)
- [Build & Flash](#build--flash)
- [Repository Structure](#repository-structure)
- [Roadmap](#roadmap)
- [License & Acknowledgements](#license--acknowledgements)

---

## Key Features

| Area | Description |
|---|---|
| **Cell monitoring** | LTC6803-2/-4 over SPI (addressed mode, PEC-checked), 1.5 mV/LSB, 300 ms update cycle |
| **Scalable pack** | 1–16 modules × 1–12 cells per module, set at runtime (default **15S** = 3 modules × 5 cells) |
| **Protection** | Cell/pack over- & under-voltage, charge/discharge over-current, cell/board over- & under-temperature, cell imbalance |
| **Debounce & hysteresis** | Per-cell timers: a fault is latched only after the condition persists for the cut-off time, and released at a separate release threshold |
| **SOC estimation** | OCV lookup table (6 breakpoints, 1 % resolution) with current-based IR-drop compensation |
| **Relay control** | Auto-start on boot or CAN command; automatic re-close once a relay-cutting fault clears |
| **Telemetry** | CAN 2.0B, 29-bit extended IDs, 5 status frames every 2 s, multi-pack addressing by device ID |
| **Configuration** | ANSI-colored UART CLI (115200 8N1) with menu-based parameter editing and a live dashboard |
| **Persistence** | All parameters stored in I²C EEPROM, range-checked on boot with fallback to safe defaults |

---

## System Architecture

```mermaid
flowchart LR
    subgraph PACK["Battery pack"]
        M0["Module 0<br/>LTC6803 + 2× NTC"]
        M1["Module 1<br/>LTC6803 + 2× NTC"]
        MN["Module N-1<br/>(up to 16)"]
    end

    subgraph MCU["STM32F405RG"]
        CORE["BMS core<br/>protection · SOC · relay logic"]
    end

    PACK -->|"SPI1 · addressed · PEC"| CORE
    CS["Current sensors<br/>charge / discharge"] -->|"ADC2 IN0 / ADC1 IN10"| CORE
    NTC["Board NTC"] -->|"ADC1 IN6"| CORE
    EEP[("I2C EEPROM<br/>parameters")] <-->|"I2C2 · 400 kHz"| CORE
    CORE -->|"PA1"| RLY["Main relay"]
    CORE -->|"PD2"| BZ["Buzzer"]
    CORE <-->|"CAN1 · 500 kbps"| VCU["Vehicle controller<br/>(VCU / FCC)"]
    CORE <-->|"USART2 · 115200"| PC["PC terminal<br/>(CLI)"]
```

---

## Hardware

| Item | Detail |
|---|---|
| MCU | STM32F405RG (Cortex-M4F), HSE 8 MHz → SYSCLK 128 MHz |
| Cell monitor | LTC6803-2/-4, up to 16 ICs, 12 cell inputs + 2 external thermistor inputs each |
| Current sensing | Two analog current sensors (charge / discharge), full-scale range configurable (A) |
| Parameter storage | I²C EEPROM, 7-bit address `0x50`, 16-bit word addressing |

<details>
<summary><b>Pin map</b></summary>

| Function | Pin | Peripheral / Note |
|---|---|---|
| LTC6803 SCK / MISO / MOSI | PB3 / PB4 / PB5 | SPI1, mode 3, 500 kHz |
| LTC6803 CS | PB2 | GPIO output |
| CAN RX / TX | PB8 / PB9 | CAN1 |
| UART TX / RX | PA2 / PA3 | USART2 |
| EEPROM SCL / SDA | PB10 / PB11 | I2C2 |
| Discharge current | PC0 | ADC1_IN10 |
| Charge current | PA0 | ADC2_IN0 |
| Board temperature (NTC) | PA6 | ADC1_IN6 |
| Main relay | PA1 | Active-low (LOW = closed) |
| Relay status | PA10 | GPIO input |
| Buzzer | PD2 | Active-low |

</details>

---

## Firmware Overview

The firmware is a bare-metal super-loop on STM32 HAL (generated with STM32CubeMX).

| Task | Period | Function |
|---|---|---|
| Cell voltage acquisition | 300 ms | `BMS_Voltage_Config()` — start ADC conversion and read every LTC6803 |
| Protection checks | 300 ms | `BMS_Warnig_Config()` — voltage, temperature, imbalance, current, error aggregation |
| Temperature acquisition | 300 ms | `BMS_Temp_Config()` — LTC6803 thermistors + board NTC |
| Current acquisition | ~2.1 s (every 7th cycle) | `Crrunt_Config()` |
| SOC update | 300 ms | `BMS_SOC_Config()` |
| UART dashboard + CAN TX | 2 s | `Polling_Config()` |
| Buzzer timing | 1 ms | `SysTick_Handler()` |

**Boot sequence:** HAL / clock / peripheral init → load parameters from EEPROM (out-of-range values fall back to defaults) → buzzer beep → super-loop. When **AutoStart** is enabled and no fault is active, the relay closes automatically 5 s after boot.

| Module | Role |
|---|---|
| `BMS.c / BMS.h` | Protection logic, SOC, temperature conversion, relay control, EEPROM parameter I/O |
| `LTC6803.c / .h` | LTC6803 SPI driver (config write, cell/temperature read, PEC8) |
| `command.c / .h` | UART CLI, setting menus, live dashboard, periodic CAN transmission |
| `can.c / .h` | CAN1 setup, TX frame builders, RX relay command handler |
| `adc.c` | Current measurement and board NTC reading |

---

## Protection Logic

Each check uses a **cut-off value**, a **release value** (hysteresis) and a **cut-off time** (debounce). Cell-level checks keep an independent timer per cell, so a single noisy sample cannot trip the pack.

```
value > cut-off       → start timer
held for cut-off time → latch fault
value < release       → clear fault
```

Default values below come from `BMS.h`. They are used when the EEPROM holds no valid value, and they can all be changed from the CLI.

| Protection | Signal | Cut-off | Release | Delay | Action |
|---|---|---|---|---|---|
| Cell over-voltage | each cell | > 4.20 V | < 4.19 V | 3 s | **Relay OFF** + fault |
| Pack over-voltage | sum of cells | > 63.0 V | < 62.9 V | 3 s | **Relay OFF** + fault |
| Cell under-voltage | each cell | < 3.00 V | > 3.10 V | 3 s | Warning |
| Pack under-voltage | sum of cells | < 45.0 V | > 46.0 V | 3 s | Warning |
| Charge over-current | charge sensor | > 99 A | below cut-off | 3 s | **Relay OFF** + fault |
| Discharge over-current | discharge sensor | > 800 A | below cut-off | 3 s | **Relay OFF** + fault |
| Cell over-temperature | LTC6803 NTCs | > 70 °C | < 69 °C | 3 s | Warning |
| Cell under-temperature | LTC6803 NTCs | < 1 °C | > 2 °C | 3 s | Warning |
| Board over-temperature | board NTC | > 70 °C | < 69 °C | 3 s | Warning |
| Cell imbalance | V<sub>max</sub> − V<sub>min</sub> | > 2.0 V | below cut-off | 3 s | **Relay OFF** + warning |

Whenever any warning or fault bit is set, the buzzer sounds and the `fault` flag is reported over CAN. While a fault is active, CAN relay-ON requests are ignored.

---

## SOC Estimation

SOC is estimated from the average cell voltage, corrected for the IR drop under load, and looked up in a configurable OCV table.

```
V_est = V_cell,avg − I_charge / 733 + I_discharge / 733
```

| SOC | 0 % | 20 % | 40 % | 60 % | 80 % | 100 % |
|---|---|---|---|---|---|---|
| OCV (V) | 3.200 | 3.543 | 3.667 | 3.826 | 3.979 | 4.100 |

Between breakpoints the table is linearly interpolated into 101 points (1 % steps). All six breakpoints can be edited from the CLI (`SetPercentage`) to match a different cell chemistry.

---

## CAN Protocol

- **Bit rate:** 500 kbps (APB1 32 MHz, prescaler 16, 1 + 2 + 1 TQ)
- **Frame:** CAN 2.0B, 29-bit extended ID, DLC 8, big-endian
- **Extended ID:** `(DeviceID << 24) | (DeviceID << 12) | MsgID`
  - e.g. Device ID 1, Summary → `0x01001201`
- **Period:** 2 s (sent from the monitoring routine)

### TX frames

| MsgID | Name | Byte layout |
|---|---|---|
| `0x201` | Summary | D0–D1: SOC × 10 (%) · D4 bit1: fault flag · D5: relay state (1 = closed) |
| `0x203` | Value | D0–D1: pack voltage × 10 (V) · D2–D3: charge current × 10 (A) · D4–D5: discharge current × 10 (A) — currents below 5 A are sent as 0 |
| `0x205` | Voltage | D0: cell V<sub>max</sub> × 10 · D1: cell V<sub>min</sub> × 10 · D2: cell V<sub>avg</sub> × 10 (V) |
| `0x207` | Temperature | D0: T<sub>max</sub> · D1: T<sub>min</sub> · D2: T<sub>avg</sub> (°C) |
| `0x211` | Warning / Fault | D0, D1, D2: warning bytes · D4, D5: fault bytes (see below) |

<details>
<summary><b>Warning / fault bit map (0x211)</b></summary>

| Byte | Bit | Meaning |
|---|---|---|
| D0 | 0 | Cell over-voltage (warning) |
| D0 | 1 | Cell under-voltage |
| D0 | 2 | Cell over-temperature |
| D0 | 3 | Cell under-temperature |
| D0 | 6 | Cell voltage imbalance |
| D0 | 7 | Pack over-voltage (warning) |
| D1 | 0 | Pack under-voltage |
| D1 | 3 | Over-current (charge or discharge) |
| D2 | 7 | Board over-temperature |
| D4 | 0 | Cell over-voltage (fault) |
| D4 | 7 | Pack over-voltage (fault) |
| D5 | 3 | Over-current (fault) |

</details>

### RX command

| Byte | Value | Action |
|---|---|---|
| D0 | `0x01` | Relay ON request |
| D0 | other | Relay OFF request |

RX commands are ignored while a fault is active.

---

## UART CLI

Connect a serial terminal that supports ANSI colors (e.g. Tera Term, PuTTY) at **115200 bps, 8N1**.

By default the terminal shows a live dashboard every 2 s: cell voltages per module, pack voltage, min/max cell with position, temperatures, currents, SOC and active warnings.

| Input | Action |
|---|---|
| `cmd` + Enter | Open the settings menu |
| `help` | List commands |
| Backspace | Delete one character |
| Esc | Clear the screen and return to the live dashboard |

```
cmd
├─ 0. Setting                  cells per module, module count, NTC count, CAN device ID
├─ 1. OverChargeProtection     cell / pack OV cut-off, release, delay
├─ 2. OverDisChargeProtection  cell / pack UV cut-off, release, delay
├─ 3. OverCurrentProtection    sensor range, max current, delay (charge / discharge)
├─ 4. Temperature              over / under temperature cut-off, release, delay
├─ 5. voltageDifferent         max cell gap, delay
├─ 6. AutoStart                close the relay automatically on boot
├─ 7. SetPercentage            OCV breakpoints for 0–100 % SOC
└─ 8. Debug                    show / hide voltage, temperature, current on the dashboard
```

Every input is range-checked, and accepted values are written to EEPROM straight away.

---

## Build & Flash

**Requirements**

- IAR Embedded Workbench for ARM (EWARM) **8.3** or later
- ST-LINK/V2 (or a compatible SWD debugger)

**Steps**

1. Open `EWARM/Project.eww` in IAR EWARM.
2. Build with **Project → Make** (`F7`).
3. Connect the ST-LINK and flash with **Project → Download and Debug** (`Ctrl + D`).

A prebuilt `.hex` image is attached to each [Release](../../releases).

---

## Repository Structure

```
.
├── Core/
│   ├── Inc/                 # Application and peripheral headers
│   └── Src/
│       ├── main.c           # Init and super-loop
│       ├── BMS.c            # Protection, SOC, temperature, relay, EEPROM parameters
│       ├── LTC6803.c        # LTC6803 SPI driver
│       ├── command.c        # UART CLI, dashboard, periodic CAN TX
│       ├── can.c            # CAN1 config, TX frames, RX handler
│       ├── adc.c            # Current and board temperature sensing
│       └── ...              # CubeMX-generated peripheral code
├── Drivers/                 # STM32F4xx HAL and CMSIS (STMicroelectronics)
└── EWARM/                   # IAR EWARM project files
```

---

## Roadmap

- [ ] Coulomb counting combined with OCV correction (EKF-based SOC)
- [ ] Passive cell balancing via the LTC6803 discharge (DCC) bits
- [ ] Move CAN transmission out of the UART monitoring routine into a dedicated scheduler
- [ ] Enable the window watchdog (WWDG) and add timeouts to blocking I²C / ADC calls
- [ ] Replace the current-change based lifespan counter with a proper SOH estimate
- [ ] Publish the CAN database as a `.dbc` file

---

## License & Acknowledgements

- Application code (`Core/`): released under the [MIT License](LICENSE).
- `Drivers/`: STM32F4xx HAL (BSD-3-Clause) and CMSIS (Apache-2.0) by STMicroelectronics and Arm. Their original license files are kept in each folder.
- The LTC6803 driver is adapted from the Analog Devices (Linear Technology) Linduino reference code.

---

## Author

**Suho Yoo** — [@yoosuho](https://github.com/yoosuho)
