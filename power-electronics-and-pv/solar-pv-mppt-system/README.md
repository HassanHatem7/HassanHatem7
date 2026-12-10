# ☀️ 50 W Fuzzy Logic MPPT Solar Charge Controller — STM32F407 & 24 V DC-DC Boost Converter (Karabük University)

<p align="left">
  <img src="https://img.shields.io/badge/Tools-MATLAB%2FSimulink_%7C_LTspice_%7C_STM32CubeMX-blue" alt="Tools" />
  <img src="https://img.shields.io/badge/Hardware-STM32F407VET6_%7C_50W_PV_%7C_24V_Boost-orange" alt="Hardware" />
  <img src="https://img.shields.io/badge/Control-Mamdani_FLC_MPPT_%7C_10kHz_CCM-purple" alt="Architecture" />
  <img src="https://img.shields.io/badge/Tracking_Efficiency-97%25--98%25_%7C_24.11V_Bench_Verified-brightgreen" alt="Outcome" />
</p>

---

## 📌 Project Overview

This graduate engineering project (Department of Electrical and Electronics Engineering, Karabük University) presents the design, simulation, and preliminary hardware prototyping of a **Fuzzy Logic Controller (FLC)** Maximum Power Point Tracking (MPPT) system for a `50 W` monocrystalline photovoltaic module. Interfaced through a Continuous Conduction Mode (CCM) **DC-DC Boost Converter** operating at `10 kHz` and controlled by an **STM32F407VET6** ARM Cortex-M4 microcontroller, the system steps up variable PV panel voltages (`3 V`–`19.1 V`) to a regulated `24 V` bus. A `25`-rule Mamdani FLC was modeled and benchmarked against conventional **Perturb and Observe (P&O)** in **MATLAB/Simulink**, achieving `97%–98%` dynamic tracking efficiency with **virtually ripple-free steady-state operation** compared to `90%–92%` for P&O. Converter dynamics were validated in **LTspice**, and a manually fabricated single-layer PCB prototype was bench-tested in open-loop mode, delivering a **stable `24.110 V` output** from a `12.00 V` input with normal component temperatures.

---

## ⚙️ System Specifications & Design Parameters

### PV Module & Operating Conditions (STC: `1000 W/m²`, `25 °C`)

| Parameter | Specification |
| :--- | :--- |
| **PV Panel Model** | **Mexxsun 50W Monocrystalline** (`MESM-50W` / `GP050.WAMNMX.002`) |
| **Nominal Rated Power ($P_{max}$)** | `50 W` (`45.84 W` at $V_{mp} \times I_{mp}$) |
| **Maximum Power Voltage ($V_{mp}$)** | `19.10 V` |
| **Maximum Power Current ($I_{mp}$)** | `2.40 A` |
| **Open-Circuit Voltage ($V_{oc}$)** | `22.11 V` |
| **Short-Circuit Current ($I_{sc}$)** | `2.57 A` |
| **Target Output Voltage ($V_{out}$)** | `24 V` DC |
| **Target Load** | `50 W` (Electronic DC Load / `10 Ω` Resistive Load / `24 V` Battery Bank) |

### DC-DC Boost Converter Electrical Design

| Symbol | Parameter | Theoretical / Calculated | Practical / Implemented |
| :---: | :--- | :---: | :---: |
| $V_{in}$ | Nominal Input Voltage | `19.10 V` | `3 V`–`19.1 V` (LTspice range) |
| $V_{out}$ | Regulated Output Voltage | `24 V` | `24.110 V` (open-loop bench) |
| $D$ | Nominal Duty Cycle | `20.42%` (`0.20417`) | `20.44%` (`CCR1 = 327`) / `20.0%` (`CCR1 = 320`) |
| $f_s$ | Switching Frequency | `10 kHz` | `10 kHz` (`TIM1_CH1`, `ARR = 1599`, `PSC = 0`) |
| $L$ | Boost Inductor ($\Delta I_L \le 30\%$ / `0.72 App`) | `541.7 µH` | `560 µH` (LTspice, `0.696 App`) / `680 µH` (PCB) |
| $C_{out}$ | Output Filter Capacitor ($\Delta V_{out} \le 50\text{ mV}_{p\text{-}p}$) | `702 µF` | `702 µF` (LTspice) / `680 µF` (PCB) |
| $C_{in}$ | Input Decoupling Capacitor | `94.2 µF` | `100 µF` |
| $I_{L,peak}$ | Peak Inductor Current | `2.75 A` | `2.40 A` avg input / `1.72 A` avg output |
| $V_{FWD}$ | Schottky Diode Forward Drop | `0.35 V` | — |
| $T_s$ | Compensator Sampling Period | `10 µs` | `50 µs` (`5e-05 s` Simulink discrete step) |
| $\eta$ | Target Power Stage Efficiency | `90%` (`45.84 W` in / `41.26 W` out) | Closed-loop hardware validation `[TBD]` |

### Hardware Bill of Materials (Preliminary Prototype)

| Functional Block | Component / Part | Key Specification |
| :--- | :--- | :--- |
| **Microcontroller** | **STM32F407VET6 Mini** | 32-bit Arm Cortex-M4 + FPU/DSP, up to `168 MHz` (`16 MHz` HSI active), `512 KB` Flash, `192 KB` SRAM, 3× `12-bit` ADC, `TIM1`/`TIM8` |
| **Power Switch** | **IRLZ44N** N-Channel MOSFET | Logic-level gate drive (LTspice model: **IRLR3802**) |
| **Freewheeling Diode** | **SR5100** Schottky Diode | `5 A`, `100 V` (PCB schematic: **SB340-E3/54**; LTspice: **1N5819**) |
| **Current Sensing** | **ACS712** (`20 A` Module) | Isolated Hall-effect current feedback to STM32 ADC |
| **Voltage Sensing** | **DC Voltage Sensor Module** | Resistive voltage divider scaled for `3.3 V` ADC input |
| **PCB** | **Single-Layer Prototype PCB** | Hand-fabricated for open-loop verification (double-layer fab planned) |

---

## 🏗️ System Architecture & Methodology

The system architecture couples a `10 kHz` CCM boost power stage with an **STM32F407VET6** digital control loop. Instantaneous PV voltage ($V_{PV}$) and current ($I_{PV}$) are sampled via the onboard `12-bit` ADCs to compute power ($P_{PV} = V_{PV} \cdot I_{PV}$). The **Mamdani Fuzzy Logic Controller** evaluates operating-point variations to output an incremental duty-cycle adjustment ($\Delta D$), which updates **TIM1 Channel 1** (`PA8`) via direct register writes.

<p align="center">
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/boost_converter_closed_loop_block_diagram.png" alt="Closed-Loop Boost Converter Block Diagram" width="85%" />
</p>

### 1. PV Characteristics & MPPT Control Principle
Under STC (`1000 W/m²`, `25 °C`), the PV module exhibits a nonlinear P-V curve peaking at `19.10 V` and `2.40 A`. At the Maximum Power Point, the slope $dP/dV = 0$; positive slopes ($dP/dV > 0$) lie in the current region to the left of the MPP, while negative slopes ($dP/dV < 0$) lie in the voltage region to the right.

<p align="center">
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/pv_module_iv_pv_curves_stc.png" alt="PV Module I-V and P-V Characteristic Curves at STC" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/pv_curve_mppt_operating_regions.png" alt="PV Curve MPPT Operating Regions" width="85%" />
</p>

### 2. Mamdani Fuzzy Logic Controller (`FUZZYIM`) Design
Unlike fixed-step **P&O** (`deltaD = 0.005`), the **Mamdani FLC** dynamically scales $\Delta D$—applying large steps far from the MPP for fast convergence and fine steps near the peak to eliminate steady-state oscillations.
- **Inference Structure:** `2` normalized inputs (`dPpv`, `dVpv` $\in$ `[-1, 1]`; slope formulation $E, \Delta E$ also documented), `1` output (`output1` / $\Delta D \in$ `[-1, 1]`), `min` AND/implication, `max` OR/aggregation, and **Centroid** defuzzification.
- **Membership Functions:** `5` overlapping triangular membership functions (`NB`, `NS`, `ZE`, `PS`, `PB`) per variable across a `25`-rule (`5 × 5`) base.

<p align="center">
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/fuzzy_inference_process_diagram.png" alt="Fuzzy Inference Process Architecture" width="85%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/flc_vs_po_mppt_flowchart.jpg" alt="FLC vs P&O MPPT Algorithm Flowcharts" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/flc_membership_functions_dppv.png" alt="FLC Triangular Membership Functions for dPpv" width="75%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/flc_3d_control_surface.png" alt="FLC 3D Control Surface" width="75%" />
</p>

### 3. STM32 Firmware & Hardware PCB Implementation
PWM generation is implemented using bare-metal register configuration on **TIM1_CH1** (`PA8`) clocked from the `16 MHz` internal HSI oscillator (`PSC = 0`, `ARR = 1599`, `f_PWM = 10 kHz`). The power stage was captured in schematic form and routed onto a single-layer prototype PCB with dedicated `PV+/PV-`, `Vout+/GND`, and `PWM` terminals.

<p align="center">
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/stm32_clock_configuration_16mhz.png" alt="STM32CubeMX 16 MHz System Clock Configuration" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/stm32_tim1_pwm_pinout_config.png" alt="STM32CubeMX TIM1 PWM and LQFP100 Pinout Configuration" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/boost_converter_pcb_schematic.png" alt="Boost Converter PCB Schematic" width="85%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/boost_converter_pcb_layout_labeled.png" alt="Boost Converter 2D Labeled PCB Layout" width="85%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/boost_converter_pcb_3d_render.png" alt="Boost Converter and STM32 3D PCB Render" width="85%" />
</p>

---

## 📊 Results & Performance Analysis

### 1. MATLAB/Simulink Benchmark: FLC vs. P&O

Both algorithms were modeled in **MATLAB/Simulink** (`50 µs` discrete step) under `1000 W/m²` and `25 °C` to compare tracking speed, steady-state ripple, and dynamic efficiency.

| Performance Metric | Perturb & Observe (P&O) | Fuzzy Logic Controller (FLC) |
| :--- | :--- | :--- |
| **Tracking Speed** | Moderate to slow | **Very fast and adaptive** |
| **Steady-State Behavior** | Continuous peak oscillations (high ripple) | **High stability, virtually ripple-free** |
| **Dynamic Tracking Efficiency** | `90%–92%` | **`97%–98%+`** |
| **Rapid Irradiance Transients** | Prone to temporary wrong-direction drift | **Instant adaptation via variable $\Delta D$** |
| **Computational Overhead** | Low (simple conditional logic) | Moderate (requires MCU with FPU, e.g., **STM32F407**) |

<p align="center">
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/simulink_po_mppt_model.png" alt="Simulink Perturb and Observe MPPT Model" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/simulink_po_mppt_waveforms.png" alt="Simulink Perturb and Observe Output Waveforms" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/simulink_flc_mppt_model.png" alt="Simulink Fuzzy Logic Controller MPPT Model" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/simulink_flc_mppt_waveforms.png" alt="Simulink Fuzzy Logic Controller Output Waveforms" width="90%" />
</p>

> **Simulation Note:** In the preliminary `10 Ω` Simulink test bench (`1000 W/m²`, `25 °C`), the FLC model stabilized smoothly at `Vout = 12.01 V`, `Iout = 1.201 A`, and `Pout = 14.43 W` (`Vpv = 7.406 V`, `Ipv = 2.547 A`, `Ppv = 18.86 W`) with negligible ripple after `< 0.05 s` settling. Full `24 V` closed-loop impedance-matched Simulink tuning is scheduled for the post-midterm phase.

### 2. LTspice Boost Converter Regulation Sweep (`10 kHz`, `R1 = 10 Ω`)

| Input Voltage ($V_{in}$) | Duty Cycle ($D$) | Steady-State Output ($V_{out}$) | Transient Behavior |
| :---: | :---: | :---: | :--- |
| `19.1 V` | `20%` (`0.20`) | `23.4 V` | Minor initial overshoot, fast settling |
| `12.0 V` | `50%` (`0.50`) | `23.5 V` | Moderate overshoot, smooth regulation |
| `10.0 V` | `60%` (`0.60`) | `24.3 V` | Elevated startup peak, settles cleanly near `24 V` |
| `6.0 V` | `75%` (`0.75`) | `23.1 V` | Higher startup ringing (`~32 V` peak), settles by `~60 ms` |
| `3.0 V` | `89%` (`0.89`) | `24.6 V` | Notable transient peak (`~29 V` at `t < 30 ms`), stable thereafter |

<p align="center">
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/ltspice_boost_sim_vin_6v_d75.jpg" alt="LTspice Boost Converter Simulation at Vin 6V D 0.75" width="90%" /><br/>
  <img src="https://raw.githubusercontent.com/HassanHatem7/HassanHatem7/main/power-electronics-and-pv/solar-pv-mppt-system/images/ltspice_boost_sim_vin_3v_d89.jpg" alt="LTspice Boost Converter Simulation at Vin 3V D 0.89" width="90%" />
</p>

### 3. Open-Loop Hardware Bench Verification

The manually etched single-layer PCB prototype was verified on the bench in open-loop operation:
- **Measured Input:** `12.00 V` DC at `0.43 A` (`5.16 W`)
- **Measured Output:** **`24.110 V` DC** (verified on digital bench multimeter)
- **Thermal Status:** No abnormal temperature rise observed across the inductor, MOSFET, or diode.

---

## 🧠 Engineering Insights, Trade-Offs & Notes

1. **Direct Logic-Level MOSFET Drive vs. Dedicated Gate Driver:** The initial prototype drives the **IRLZ44N** directly from the **STM32F407VET6** `3.3 V` GPIO (`PA8`) at `10 kHz` to minimize BOM complexity. While functional in low-power open-loop testing, driving a power MOSFET directly from a `3.3 V` pin limits gate-charge current and increases $R_{DS(on)}$ and switching losses at higher currents; a dedicated low-side gate driver IC should be evaluated for the final `50 W` revision.
2. **Startup Overshoot & Soft-Start Requirement:** LTspice transient sweeps at low input voltages (`3 V`–`6 V`, $D = 75\%$–`89%`) revealed startup voltage overshoots reaching `29 V`–`32 V` within `t < 30 ms`. Implementing a **firmware soft-start ramp** on `TIM1->CCR1` alongside overvoltage/overcurrent protection is essential before connecting sensitive `24 V` loads or battery banks.
3. **FLC Signal Alignment & Near-Zero Denominator Guard:** The mathematical slope formulation ($E = \Delta P / \Delta V$, $\Delta E$) and the Simulink FIS (`dPpv`, `dVpv`) must remain strictly aligned during C-code deployment on the STM32. In discrete ADC sampling, $\Delta V_{PV} \to 0$ near the MPP can cause division-by-zero instability, requiring a **small-denominator guard**, ADC DMA averaging/filtering, and strict saturation clamping (`D_min = 0.05`, `D_max = 0.85`).
4. **Right-Half-Plane Zero (RHPZ) & Closed-Loop Stability Roadmap:** Because a CCM boost converter exhibits a non-minimum-phase Right-Half-Plane Zero that shifts with duty cycle and load, the next project phase will derive the state-space averaged plant transfer function, verify Bode phase/gain margins, and discretize the inner compensator via the **Tustin transformation** for real-time STM32 execution.
5. **PCB Upgrade & Production Readiness:** The hand-fabricated single-layer board successfully validated circuit topology and continuity, but lacks a dedicated ground plane and tight high-$di/dt$ switching loops. Transitioning to a **professionally manufactured double-layer PCB** with a solid ground plane, unified Schottky diode selection (**SR5100**), and integrated **ACS712** / voltage-divider routing will reduce switching noise and EMI prior to outdoor PV field testing.

---

## 📂 Repository Structure & Downloads

* 📄 **[Download Full Project Report (PDF)](files/GRADUATE_PROJECT_MIDTERM_PROGRESS_REPORT.pdf)**
* 🖼️ **`images/`** - System block diagrams, PV I-V/P-V curves, FLC vs. P&O flowcharts, membership functions, 3D fuzzy control surface, MATLAB/Simulink models & waveforms, LTspice transient plots, STM32CubeMX clock/TIM1 screenshots, and PCB schematic/2D/3D renders.
* 📂 **`files/`** - Graduate Project Midterm Progress Report (`.pdf`) and FLC MPPT Technical Report (`.docx`).

---

### Missing / Pending Values (`[TBD]`)
- Closed-loop experimental hardware tracking efficiency, settling time, and measured output-voltage ripple under live solar irradiance (scheduled for the post-midterm hardware integration phase).
