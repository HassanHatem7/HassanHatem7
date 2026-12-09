# ⚡ 12V / 50Hz SCR Phase-Controlled Half-Wave Rectifier — Multi-Stage Simulation & Custom PCB (Karabük University)

[https://img.shields.io/badge/Tools-LTspice_%7C_Proteus_%7C_EasyEDA-0078D4?style=for-the-badge]
[https://img.shields.io/badge/SCR-MCR100--6_(400V_Vdrm]-E63946?style=for-the-badge)
[https://img.shields.io/badge/Domain-Power_Electronics_%7C_Single--Sided_PCB-2A9D8F?style=for-the-badge]
[https://img.shields.io/badge/Phase_Control-0°--180°_%7C_3.82V_Max_Vdc-F4A261?style=for-the-badge]

---

## 📌 Project Overview

This project presents the end-to-end theoretical design, multi-platform simulation, custom PCB engineering, and laboratory hardware validation of a **phase-controlled half-wave rectifier** developed for the `E2E350` Power Electronics course at **Karabük University**. Built around an **MCR100-6 Silicon Controlled Rectifier (SCR)** and a dual-stage RC phase-shift triggering network, the system delivers continuously adjustable DC power across a `10 Ω` resistive load from a `12 V` peak, `50 Hz` sinusoidal source. The design workflow progressed from analytical modeling to transient verification in **LTspice** and **Proteus**, breadboard troubleshooting with a hardware gate-synchronization compensation diode, and final migration onto a single-sided `1.6 mm` FR-4 PCB validated on a **Hantek DSO4104B** digital storage oscilloscope—achieving **full positive half-cycle firing angle control (`~0°` to `~180°`)** with strong correlation between simulated and measured waveforms.

---

## ⚙️ System Specifications & Design Parameters

### Electrical & Operating Specifications

| Parameter | Design Value / Range | Engineering Basis / Notes |
| :--- | :--- | :--- |
| **AC Input Voltage ($V_m$)** | `12 V` peak (`50 Hz`) | Design reference for theoretical and LTspice transient analysis |
| **Load Resistance ($R_L$)** | `10 Ω` | Purely resistive load for baseline phase-control characterization |
| **Firing Angle Range ($\alpha$)** | `~0°` to `~180°` | Continuously adjustable across the positive half-cycle via `100 kΩ` potentiometer |
| **Max Theoretical Average Output ($V_{dc,\max}$)** | `3.82 V` | Evaluated at $\alpha = 0^\circ$ for `12 V` peak input ($V_{dc} = \frac{V_m}{2\pi}(1 + \cos\alpha)$) |
| **Max Theoretical RMS Output ($V_{rms,\max}$)** | `6.00 V` | Evaluated at $\alpha = 0^\circ$ for `12 V` peak input ($V_{rms} = \frac{V_m}{2}$) |
| **SCR Off-State Voltage Rating ($V_{DRM}$)** | `400 V` | Upgraded from **MCR100-3** to **MCR100-6** for transient noise margin |
| **PCB Stackup & Thickness** | Single-sided `FR-4`, `1.6 mm` | `1.510 mm` dielectric, `0.035 mm` (`1 oz`) copper, `0.010 mm` solder mask |

### Component Bill of Materials (BOM)

| RefDes | Component | Specification / Package | Functional Role |
| :--- | :--- | :--- | :--- |
| **Q1 / U1** | **MCR100-6** | `400 V` $V_{DRM}$ SCR, `TO-92` | Primary solid-state phase-controlled switching element (upgraded from **MCR100-3** / **2N5064** sim models) |
| **R_L** | Load Resistor | `10 Ω`, through-hole | Primary power dissipation load |
| **PR2** | Precision Trimpot | `100 kΩ` (`W104` on PCB; `50 kΩ` in EasyEDA schematic) | Adjusts RC time constant ($\tau = RC$) to sweep firing angle $\alpha$ |
| **R1 / R4** | Gate Series Resistor | `68 kΩ`, through-hole | Limits gate current and forms second RC phase-shift stage |
| **C1, C2** | Phase-Shift Capacitors (×2) | `0.1 µF` (`100 nF`), electrolytic on fabricated PCB | Establishes firing delay before reaching SCR gate trigger threshold ($V_{GT}$) |
| **D1** | **1N4007** Diode | General-purpose rectifier, `DO-41` | Steering & gate reverse-breakdown protection; synchronizes capacitor discharge at `50 Hz` |
| **D_comp** | Compensation Diode | Hardware lab modification | Clamps trigger path to maintain sharp gate pulses under function generator voltage sag |
| **P1, P2** | I/O Connectors | `2.54 mm` `2`-pin headers / terminal blocks | Secure AC input and load output interfacing |

---

## 🏗️ System Architecture & Methodology

### 1. Theoretical Modeling & RC Triggering Network
The average DC output voltage and RMS output voltage across the `10 Ω` resistive load are governed by the firing angle $\alpha$:

$$V_{dc} = \frac{V_m}{2\pi}(1 + \cos\alpha), \qquad V_{rms} = V_m \sqrt{\frac{1}{2\pi}\left(\frac{\pi - \alpha}{2} + \frac{\sin(2\alpha)}{4}\right)}$$

Triggering is achieved via a two-stage RC phase-shift network charging two `0.1 µF` capacitors through the variable potentiometer and `68 kΩ` gate resistor until the gate-to-cathode voltage exceeds $V_{GT}$. The **1N4007** steering diode blocks negative half-cycle reverse bias at the gate and resets the RC timing network synchronously with every `50 Hz` zero crossing.

### 2. Multi-Platform Simulation (**LTspice** & **Proteus**)
Before hardware assembly, transient behavior (`.tran 0 100m 0 100u`) was verified in **LTspice** to inspect SCR switching transitions and parasitic gate effects, followed by real-time interactive virtual oscilloscope validation in **Proteus** to confirm truncated sine-wave conduction across potentiometer sweeps.

[media/ltspice_schematic.jpg]
*Figure 1: LTspice schematic of the phase-controlled half-wave rectifier with dual-stage RC gate triggering.*

[media/proteus_simulation_oscilloscope.jpg]
*Figure 2: Proteus schematic and real-time virtual Digital Oscilloscope confirming truncated half-wave conduction (`5 V/div`, `5 ms/div`).*

### 3. Custom PCB Design & Physical Fabrication (**EasyEDA Pro**)
Following breadboard verification, the finalized schematic was migrated into **EasyEDA Pro** on a compact single-sided `1.6 mm` FR-4 board (`Controlled HWR`). High-current power traces feeding the `10 Ω` load were widened to minimize copper resistance and thermal rise, while the low-power RC triggering network was physically separated from power paths to prevent EMI-induced false triggering.

[media/easyeda_pcb_schematic.png]
*Figure 3: Finalized EasyEDA Pro schematic with MCR100-6 SCR, RC phase-shift stage, and P1/P2 I/O headers.*

[media/pcb_2d_layout_bottom.png]
*Figure 4: Single-sided 2D bottom copper layout highlighting widened power traces and isolated RC control routing.*

[media/pcb_3d_top_view.png]
*Figure 5: 3D top-side PCB render showing component placement and through-hole footprints.*

[media/pcb_3d_bottom_view.png]
*Figure 6: 3D bottom-side PCB render illustrating copper pour, trace clearances, and silkscreen markings.*

[media/fabricated_pcb_prototype.jpg]
*Figure 7: Assembled and soldered single-sided PCB prototype featuring the `100 kΩ` (`W104`) trimpot, dual `0.1 µF` capacitors, and I/O jumper harness.*

---

## 📊 Results & Performance Analysis

### Verification Summary

| Verification Stage | Platform / Instrument | Key Settings & Parameters | Observed Engineering Outcome |
| :--- | :--- | :--- | :--- |
| **Analytical Model** | Hand Calculation | `12 V` peak, `50 Hz`, `10 Ω` load | `3.82 V` max $V_{dc}$ at $\alpha = 0^\circ$; established SCR Safe Operating Area (SOA) bounds |
| **Transient Simulation** | **LTspice** | `.tran 0 100m 0 100u`, **MCR100-3** | Verified sharp anode-voltage drop at firing instant and clean truncated load waveform |
| **Interactive Simulation** | **Proteus** | Virtual DSO (`5 V/div`, `5 ms/div`), **2N5064** | Confirmed smooth, predictable firing-angle sweep across the positive half-cycle |
| **Hardware Bench Test** | **Hantek DSO4104B** (`100 MHz`, `1 GSa/s`) | Ch2: `940 mV/div` (DC), `10 ms/div` & `20 ms/div`, `12.50`–`25.00 kSa/s`, Trig: `564 mV` | **Stable, repeatable periodic SCR switching** matching simulated phase-controlled waveform morphology |
| **Quantitative Lab Sweep** | **Hantek DSO4104B** / Multimeter | Measured $V_{dc}$ & $V_{rms}$ at $\alpha = 30^\circ, 60^\circ, 90^\circ, 120^\circ$ | `[TBD]` |

### Experimental Oscilloscope Captures (**Hantek DSO4104B**)

[media/oscilloscope_single_cycle_waveform.jpg]
*Figure 8: Zoomed single-cycle capture (`10 ms/div`, `25.00 kSa/s`, `940 mV/div`) showing clean SCR turn-on transition from forward blocking to low on-state conduction voltage.*

[media/oscilloscope_multi_cycle_waveform.jpg]
*Figure 9: Multi-cycle capture (`20 ms/div`, `12.50 kSa/s`, `940 mV/div`) confirming stable, jitter-free periodic phase-controlled switching with zero erratic multi-triggering.*

[media/oscilloscope_bench_test_setup.jpg]
*Figure 10: Complete laboratory bench test setup on the Hantek DSO4104B oscilloscope.*

---

## 🧠 Engineering Insights, Trade-Offs & Notes

1. **Dynamic Range Optimization (`20 kΩ` Fixed vs. `100 kΩ` Potentiometer):** Initial LTspice runs using a `20 kΩ` fixed resistor severely constrained the achievable phase-shift delay, preventing full positive half-cycle modulation. Replacing it with a `100 kΩ` precision potentiometer expanded the RC time constant enough to sweep $\alpha$ from near `0°` to nearly `180°` across the `50 Hz` cycle.
2. **Real-World Lab Adaptation (Input Sag Compensation):** During breadboard testing, the laboratory function generator exhibited output voltage sag under the `10 Ω` load, failing to hold a clean `12 V` peak and softening the gate trigger edge. Adding a **compensation diode** into the synchronization path clamped the trigger reference and restored a crisp, reliable gate firing pulse.
3. **Component Derating & Transient Margin (**MCR100-3** vs. **MCR100-6**):** While the **MCR100-3** sufficed in ideal LTspice simulations, the physical prototype was upgraded to the **MCR100-6** (`400 V` $V_{DRM}$) to provide substantial voltage headroom against switching spikes and bench-level transient noise without altering the `TO-92` footprint.
4. **EMI-Aware Single-Sided PCB Partitioning:** Isolating the high-impedance RC gate network from the widened `10 Ω` load traces prevented $dv/dt$ coupling and electromagnetic interference from causing spurious SCR latching, turning a fragile breadboard circuit into a repeatable educational power module.
5. **Future Upgrade Path (Inductive Loads & Galvanic Isolation):** The current topology is optimized for purely resistive loads (`10 Ω`). For inductive loads (e.g., DC motors or solenoids), future revisions should incorporate a **freewheeling diode** across the load and an **RC snubber network** across the SCR to suppress $dv/dt$ false triggering, alongside an **opto-isolator** (e.g., MOC30xx series) for galvanic isolation at higher AC mains voltages.

---

## 📂 Repository Structure & Downloads

* 📄 **[Download Full Project Report (PDF)](files/Technical_Design_Report_Advanced_Phase_Controlled_Half_Wave_Rectification.pdf)**
* 🖼️ **`media/`** - LTspice schematic (`ltspice_schematic.jpg`), Proteus virtual oscilloscope capture (`proteus_simulation_oscilloscope.jpg`), EasyEDA Pro schematic & 2D/3D PCB renders (`easyeda_pcb_schematic.png`, `pcb_2d_layout_bottom.png`, `pcb_3d_top_view.png`, `pcb_3d_bottom_view.png`), fabricated PCB photo (`fabricated_pcb_prototype.jpg`), and Hantek DSO4104B bench waveforms (`oscilloscope_single_cycle_waveform.jpg`, `oscilloscope_multi_cycle_waveform.jpg`, `oscilloscope_bench_test_setup.jpg`).
* 📂 **`files/`** - Complete technical design report PDF (`Technical_Design_Report_Advanced_Phase_Controlled_Half_Wave_Rectification.pdf`).
