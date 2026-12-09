# Phase-Controlled Half-Wave Rectifier

## Project Title & Badges

![Power Electronics](https://img.shields.io/badge/Domain-Power_Electronics-0b7285)  ![Electrical Engineering](https://img.shields.io/badge/Engineering-Electrical-343a40)  ![SCR](https://img.shields.io/badge/Component-SCR-0077b6)  ![PCB](https://img.shields.io/badge/Hardware-PCB-0077b6)


## Overview / Initial Explanation

This project presents the design, multi-platform simulation, custom PCB implementation, and hardware bench testing of a **phase-controlled half-wave rectifier** built around an **MCR100-6 Silicon Controlled Rectifier (SCR)** (`400 V` $V_{DRM}$). By tuning a dual-stage RC phase-shift triggering network with a `100 kΩ` potentiometer, the firing angle ($\alpha$) is smoothly adjusted across the positive half-cycle (`~0°` to `~180°`) to regulate the average DC power delivered to a `10 Ω` resistive load from a `12 V` peak, `50 Hz` AC source. Developed for the `E2E350` Power Electronics course at **Karabük University**, the workflow spans analytical modeling, **LTspice** and **Proteus** verification, single-sided `1.6 mm` FR-4 PCB layout in **EasyEDA Pro**, and **Hantek DSO4104B** oscilloscope validation.

## System Specifications & Component BOM

### Design & Operating Parameters

| Parameter | Design Value / Range | Engineering Notes |
| :--- | :--- | :--- |
| **AC Input Voltage ($V_m$)** | `12 V` peak (`50 Hz`) | Design reference for analytical & transient simulation |
| **Load Resistance ($R_L$)** | `10 Ω` | Purely resistive load |
| **Firing Angle Range ($\alpha$)** | `~0°` to `~180°` | Full positive half-cycle modulation via `100 kΩ` trimpot |
| **Max Theoretical Average Voltage ($V_{dc,\max}$)** | `3.82 V` | At $\alpha = 0^\circ$ ($V_{dc} = \frac{V_m}{2\pi}(1 + \cos\alpha)$) |
| **Max Theoretical RMS Voltage ($V_{rms,\max}$)** | `6.00 V` | At $\alpha = 0^\circ$ ($V_{rms} = \frac{V_m}{2}$) |
| **SCR Off-State Rating ($V_{DRM}$)** | `400 V` | Upgraded from **MCR100-3** to **MCR100-6** for transient noise margin |
| **PCB Stackup** | Single-sided `FR-4`, `1.6 mm` | `0.035 mm` (`1 oz`) copper, widened load traces, isolated RC control section |

### Component Bill of Materials (BOM)

| RefDes | Component | Specification / Package | Functional Role |
| :--- | :--- | :--- | :--- |
| **Q1 / U1** | **MCR100-6** SCR | `400 V` $V_{DRM}$, `TO-92` | Primary phase-controlled solid-state switching element |
| **R_L** | Load Resistor | `10 Ω`, through-hole | Primary power dissipation load |
| **PR2** | Precision Trimpot | `100 kΩ` (`W104` on PCB) | Adjusts RC time constant ($\tau = RC$) to sweep firing angle $\alpha$ |
| **R1 / R4** | Gate Series Resistor | `68 kΩ`, through-hole | Limits gate current and forms second RC phase-shift stage |
| **C1, C2** | Phase-Shift Capacitors (×2) | `0.1 µF` (`100 nF`) | Establishes firing delay before reaching SCR gate threshold ($V_{GT}$) |
| **D1** | **1N4007** Diode | `DO-41` | Gate reverse-breakdown protection & `50 Hz` capacitor discharge sync |
| **D_comp** | Compensation Diode | Lab hardware modification | Clamps trigger path to keep gate pulse sharp under input voltage sag |
| **P1, P2** | I/O Connectors | `2.54 mm` `2`-pin headers | AC input and rectified load output interfacing |

## Visual Showcase

[images/simulation-waveform.jpg]

[images/scope-waveform.jpg]

[images/prototype.jpg]

## Results & Testing

| Verification Stage | Platform / Instrument | Key Settings & Parameters | Observed Outcome |
| :--- | :--- | :--- | :--- |
| **Analytical Model** | Hand Calculation | `12 V` peak, `50 Hz`, `10 Ω` | Verified `3.82 V` max $V_{dc}$ at $\alpha = 0^\circ$ and SCR Safe Operating Area |
| **Transient Simulation** | **LTspice** | `.tran 0 100m 0 100u`, **MCR100-3** | Confirmed sharp anode turn-on drop and truncated sine-wave load output |
| **Interactive Simulation** | **Proteus** | Virtual DSO (`5 V/div`, `5 ms/div`), **2N5064** | Confirmed smooth, predictable firing-angle sweep across the positive half-cycle |
| **Hardware Bench Test** | **Hantek DSO4104B** | Ch2 `940 mV/div` (DC), `10`/`20 ms/div`, Trig `564 mV` | **Stable, repeatable periodic SCR switching** matching simulated waveform shape |
| **Quantitative Lab Sweep** | Bench DSO / DMM | Measured $V_{dc}$ & $V_{rms}$ at $\alpha = 30^\circ, 60^\circ, 90^\circ, 120^\circ$ | `[TBD]` |

### Hardware Troubleshooting & Engineering Improvements
- **Control Range Expansion:** Replaced the initial `20 kΩ` fixed resistor with a `100 kΩ` potentiometer to extend firing-angle coverage across nearly the full `0°`–`180°` positive half-cycle.
- **Voltage Sag Compensation:** Added a synchronization **compensation diode** during breadboard testing to preserve a sharp gate trigger edge when the laboratory function generator sagged under the `10 Ω` load.
- **Transient Safety Margin:** Upgraded the SCR from **MCR100-3** to **MCR100-6** (`400 V` $V_{DRM}$) to guard against bench-level voltage spikes.
- **EMI-Aware PCB Layout:** Widened high-current traces to the `10 Ω` load and physically isolated the RC triggering network to prevent EMI-induced false triggering.

## My Role & Contributions

> `[TBD]` — *Specify whether this project was completed individually or in a team, and list your exact responsibilities (e.g., LTspice/Proteus simulation, EasyEDA PCB layout, hardware assembly, and oscilloscope validation).*

## Key Skills & Competencies Acquired

- SCR phase-angle control and dual-stage RC triggering network design
- Single-phase controlled rectification analysis ($V_{dc}$, $V_{rms}$, and SOA verification)
- Multi-platform circuit simulation (**LTspice** and **Proteus**)
- Single-sided power PCB layout and EMI-aware routing (**EasyEDA Pro**)
- Hardware troubleshooting, compensation circuit adaptation, and oscilloscope validation (**Hantek DSO4104B**)

## Repository Structure

- `images/` contains simulation, oscilloscope, and prototype images (`simulation-waveform.jpg`, `scope-waveform.jpg`, `prototype.jpg`).
- `files/docs-reports/` contains the full technical design report PDF (`Technical_Design_Report_Advanced_Phase_Controlled_Half_Wave_Rectification.pdf`).
