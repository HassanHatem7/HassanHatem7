# TUBITAK 2209-A Solar Energy Project - Fuzzy MPPT

## Project Title & Badges

![Research](https://img.shields.io/badge/Domain-Research-6f42c1)  ![Competition](https://img.shields.io/badge/Engineering-Competition-00599c)  ![Solar PV](https://img.shields.io/badge/Technology-Solar_PV-2f9e44)  ![STM32](https://img.shields.io/badge/Platform-STM32-03234b)

## Overview / Initial Explanation

A proposed photovoltaic maximum-power-point tracking system combining a PV source, a DC-DC Boost stage, voltage/current sensing, and a fuzzy-logic controller. The project documents describe STM32-based control and MATLAB/Simulink analysis, with comparisons to Perturb and Observe and Incremental Conductance. The supplied Arduino sketch declares 25 kHz PWM and references `fis_header.h`, which is absent from the source folder.

## Visual Showcase

![PV module reference image](images/pv-panel-reference.png)

## My Role & Contributions

The TÜBİTAK material establishes the research context but not whether Hassan worked individually or in a team, nor his exact responsibilities. Please confirm the project format and your contributions.

## Key Skills & Competencies Acquired

- Photovoltaic system and MPPT concepts
- Fuzzy-inference control structure
- DC-DC Boost converter fundamentals
- Embedded PWM and analog-signal acquisition
- MATLAB/Simulink model review

## Repository Structure

- `images/` contains a PV-module reference image.
- `files/firmware/` contains the supplied Arduino sketch and dependency note.
- `files/simulation/` contains the supplied Simulink model.
- `files/docs-reports/` contains a sanitized technical excerpt; administrative identity pages are omitted.

## Results & Testing

The proposal excerpt states design and comparison objectives. It does not document completed hardware validation or quantitative MPPT results. The sketch references a missing `fis_header.h`; no build or hardware test was run during portfolio organization.
