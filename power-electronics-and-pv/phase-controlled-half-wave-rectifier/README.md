# ⚡ Phase-Controlled Half-Wave Rectifier

[https://img.shields.io/badge/Domain-Power_Electronics-0b7285?style=for-the-badge]
[https://img.shields.io/badge/Tools-LTspice_%7C_Proteus_%7C_EasyEDA-343a40?style=for-the-badge]
[https://img.shields.io/badge/SCR-MCR100--6_(400V_Vdrm]-0077b6?style=for-the-badge)
[https://img.shields.io/badge/Hardware-Single--Sided_PCB-2a9d8f?style=for-the-badge]

---

## 📌 Overview

An **SCR-based phase-controlled half-wave rectifier** designed to deliver variable DC power across a `10 Ω` resistive load from a `12 V` peak, `50 Hz` AC source by adjusting the firing angle ($\alpha$). Developed for the `E2E350` Power Electronics course at **Karabük University**, the project covers analytical modeling, transient verification in **LTspice** and **Proteus**, breadboard troubleshooting with an **MCR100-6** thyristor (`400 V` $V_{DRM}$), custom single-sided `1.6 mm` FR-4 PCB design in **EasyEDA Pro**, and hardware waveform validation using a **Hantek DSO4104B** oscilloscope.

---

## ⚙️ System Specifications & Design Parameters

| Parameter | Specification | Notes |
| :--- | :--- | :--- |
| **AC Input Voltage ($V_m$)** | `12 V` peak (`50 Hz`) | Design reference for analytical & LTspice modeling |
| **Load Resistance ($R_L$)** | `10 Ω` | Purely resistive load |
| **Firing Angle Control ($\alpha$)** | `~0°` to `~180°` | Full positive half-cycle control via `100 kΩ` potentiometer |
| **Max Theoretical Average Output ($V_{dc,\max}$)** | `3.82 V` | At $\alpha = 0^\circ$ ($V_{dc} = \frac{V_m}{2\pi}(1 + \cos\alpha)$) |
| **Max Theoretical RMS Output ($V_{rms,\max}$)** | `6.00 V` | At $\alpha = 0^\circ$ ($V_{rms} = \frac{V_m}{2}$) |
| **SCR Voltage Rating ($V_{DRM}$)** | `400 V` | **MCR100-6** selected over **MCR100-3** for lab transient margin |
| **PCB Substrate & Stackup** | Single-sided `FR-4`, `1.6 mm` | `0.035 mm` (`1 oz`) copper, widened load traces, isolated RC section |

### Component Bill of Materials (BOM)

| RefDes | Component | Value / Rating | Role in Circuit |
| :--- | :--- | :--- | :--- |
| **Q1 / U1** | **MCR100-6** SCR | `400 V` $V_{DRM}$, `TO-92` | Primary phase-controlled solid-state switch |
| **R_L** | Load Resistor | `10 Ω` | Primary resistive power load |
| **PR2** | Precision Trimpot | `100 kΩ` (`W104` on PCB) | Tunes RC time constant ($\tau = RC$) to sweep $\alpha$ |
| **R1 / R4** | Gate Series Resistor | `68 kΩ` | Gate current limiting & secondary phase-shift stage |
| **C1, C2** | Phase-Shift Capacitors (×2) | `0.1 µF` (`100 nF`) | Generates firing delay before reaching gate threshold ($V_{GT}$) |
| **D1** | **1N4007** Diode | `DO-41` | Gate reverse-voltage protection & `50 Hz` discharge synchronization |
| **D_comp** | Compensation Diode | Lab hardware addition | Clamps trigger path to maintain sharp gate pulses under input sag |
| **P1, P2** | I/O Headers / Terminals | `2.54 mm` `2`-pin | AC input and rectified load output connections |

---

## 🖼️ Visual Showcase

### 1. Circuit Simulation (**LTspice** & **Proteus**)

[media/ltspice_schematic.jpg]
*LTspice transient schematic of the SCR half-wave rectifier and dual-stage RC triggering network.*

[media/proteus_simulation_oscilloscope.jpg]
*Proteus schematic and virtual Digital Oscilloscope verifying truncated half-wave conduction (`5 V/div`, `5 ms/div`).*

### 2. PCB Engineering & Fabricated Prototype (**EasyEDA Pro**)

[media/easyeda_pcb_schematic.png]
*Finalized EasyEDA Pro schematic with MCR100-6 SCR, RC triggering network, and P1/P2 connectors.*

[media/pcb_2d_layout_bottom.png]
*Single-sided 2D bottom copper layout with widened power traces and physically isolated RC control routing.*

| 3D Top View | 3D Bottom View |
| :---: | :---: |
| [media/pcb_3d_top_view.png] | [media/pcb_3d_bottom_view.png] |

[media/fabricated_pcb_prototype.jpg]
*Assembled single-sided PCB prototype featuring the `100 kΩ` (`W104`) trimpot, dual `0.1 µF` capacitors, and I/O harness.*

### 3. Hardware Bench Testing (**Hantek DSO4104B**)

[media/oscilloscope_single_cycle_waveform.jpg]
*Zoomed single-cycle capture (`10 ms/div`, `25.00 kSa/s`, `940 mV/div`) confirming crisp SCR turn-on transition.*

[media/oscilloscope_multi_cycle_waveform.jpg]
*Multi-cycle capture (`20 ms/div`, `12.50 kSa/s`, `940 mV/div`) demonstrating stable periodic switching with zero erratic multi-triggering.*

[media/oscilloscope_bench_test_setup.jpg]
*Full laboratory bench measurement setup on the Hantek DSO4104B digital storage oscilloscope.*

---

## 📊 Results & Testing

| Verification Stage | Tool / Instrument | Test Configuration | Outcome |
| :--- | :--- | :--- | :--- |
| **Analytical Bounds** | Theoretical Model | `12 V` peak, `50 Hz`, `10 Ω` | Verified `3.82 V` max $V_{dc}$ at $\alpha = 0^\circ$ and SCR Safe Operating Area |
| **Transient Simulation** | **LTspice** | `.tran 0 100m 0 100u`, **MCR100-3** | Confirmed expected anode drop and truncated half-wave load output |
| **Real-Time Simulation** | **Proteus** | Virtual DSO (`5 V/div`, `5 ms/div`), **2N5064** | Verified smooth firing-angle sweep across the positive half-cycle |
| **Hardware Validation** | **Hantek DSO4104B** | Ch2 `940 mV/div` (DC), `10`/`20 ms/div`, Trig `564 mV` | **Stable periodic phase-controlled switching** matching simulated waveforms |
| **Measured $V_{dc}$ / $V_{rms}$ Sweep** | Bench DSO / DMM | $\alpha = 30^\circ, 60^\circ, 90^\circ, 120^\circ$ | `[TBD]` |

### Key Troubleshooting & Design Improvements
- **Expanded Control Range:** Upgraded the initial `20 kΩ` fixed resistor to a `100 kΩ` potentiometer to unlock full `~0°`–`~180°` positive half-cycle modulation.
- **Input Voltage Sag Compensation:** Added a synchronization **compensation diode** during breadboard testing to preserve sharp gate pulses when the lab function generator sagged under the `10 Ω` load.
- **Higher Transient Margin:** Substituted **MCR100-3** with **MCR100-6** (`400 V` $V_{DRM}$) to protect against lab voltage spikes.
- **EMI-Resistant Layout:** Physically separated the RC triggering path from widened high-current load traces on the custom PCB to prevent premature false triggering.

---

## 👤 My Role & Contributions

> `[TBD]` — *Confirm whether this project was completed individually or as part of a team, and specify your exact contributions (e.g., circuit simulation, PCB layout in EasyEDA, soldering, and oscilloscope verification).*

---

## 🛠️ Key Skills & Competencies Acquired

- SCR phase-angle control & RC triggering network design
- Single-phase controlled rectification modeling ($V_{dc}$, $V_{rms}$, SOA analysis)
- Multi-platform circuit simulation (**LTspice** & **Proteus**)
- Single-sided power PCB layout & EMI-aware routing (**EasyEDA Pro**)
- Hardware debugging, compensation circuits, and oscilloscope waveform validation (**Hantek DSO4104B**)

---

## 📂 Repository Structure

* 📄 **[Download Full Project Report (PDF)](files/Technical_Design_Report_Advanced_Phase_Controlled_Half_Wave_Rectification.pdf)**
* 🖼️ **`media/`** — Simulation schematics (`ltspice_schematic.jpg`, `proteus_simulation_oscilloscope.jpg`), EasyEDA PCB views (`easyeda_pcb_schematic.png`, `pcb_2d_layout_bottom.png`, `pcb_3d_top_view.png`, `pcb_3d_bottom_view.png`), fabricated hardware (`fabricated_pcb_prototype.jpg`), and oscilloscope captures (`oscilloscope_single_cycle_waveform.jpg`, `oscilloscope_multi_cycle_waveform.jpg`, `oscilloscope_bench_test_setup.jpg`).
* 📂 **`files/`** — Complete technical design report (`Technical_Design_Report_Advanced_Phase_Controlled_Half_Wave_Rectification.pdf`).

