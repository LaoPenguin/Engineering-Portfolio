<div align="center">

# Zhenhuan Shao
### Engineering Portfolio

**Digital IC Design · Computer Architecture · AI Hardware**

[CCIC Processor](#01--risc-v-processor-design) · [DIC Sensor Interface](#02--digital-sensor-interface) · [Photonics Research](#03--photonic-filter-research) · [TDPS Radar & Display](#04--embedded-radar-and-display) · [GFET Modelling](#05--gfet-device-modelling) · [GitHub](https://github.com/LaoPenguin)

</div>

---

I am an undergraduate in Microelectronic Science and Engineering in the joint programme between the **University of Electronic Science and Technology of China** and the **University of Glasgow**. My primary interests are digital integrated circuits, processor architecture, and AI hardware.

The projects below follow my work from **processor RTL and execution control** to **digital physical implementation**, complemented by device simulation, photonic research, and embedded radar/display integration.

## 01 · RISC-V Processor Design

**CCIC · Two-person team · 2026**

`SystemVerilog` · `Vivado / XSim` · `RV32I / RV32IM`

A four-stage processor developed for the CCIC competition, followed by an RV32M extension. The team received the **Southwest China Regional Third Prize**.

[![Competition RV32I architecture showing IF, ID, EX, LSU, WB, memory, and peripheral interfaces](projects/CCIC_Risc%20V_CPU/assets/rv32i-architecture.png)](projects/CCIC_Risc%20V_CPU/assets/rv32i-architecture.png)

*Competition RV32I architecture. I designed IF–ID–EX and the register pending table; my teammate primarily implemented LSU and WB.*

- **My work:** pipeline control, dependency tracking, and stall/ready propagation; later multiplication/division RTL, execution integration, and CSR-related logic.
- **Design detail:** the later divider processes four bits per iteration using a radix-16 structure, completing arithmetic in eight iterations.
- **Evidence:** competition bitstream demonstration on the organiser's platform; later whole-core RV32M program simulation in XSim. The two stages are documented separately.

**[Explore the project →](projects/CCIC_Risc%20V_CPU/README.md)** · [Competition demonstration video](projects/CCIC_Risc%20V_CPU/videos/rv32i-coe0-demo.mp4)

---

## 02 · Digital Sensor Interface

**Design of Integrated Circuits · Coursework · 2026**

`VHDL / Verilog` · `Fixed-point Arithmetic` · `Cadence Innovus`

A digital subsystem for a PT100 temperature interface, combining calibration, conversion control, out-of-range indication, and serial output.

[![Digital sensor-interface RTL showing calibration, control, alarm, clock divider, and serial output](projects/DIC_Sensor_Interface/assets/digital-top-rtl.png)](projects/DIC_Sensor_Interface/assets/digital-top-rtl.png)

*Digital architecture: five functional blocks coordinate ADC conversion, temperature processing, and output.*

[![Innovus physical layout of the digital sensor-interface block](projects/DIC_Sensor_Interface/assets/digital-layout.png)](projects/DIC_Sensor_Interface/assets/digital-layout.png)

*Digital_Top physical implementation in Innovus. This is the digital block, not an integrated layout of the complete mixed-signal system.*

- **My work:** digital RTL, testbenches, Q12 calibration, physical implementation, and the ADC–digital interface specification. The ADC group implemented the proposed interface on its side.
- **Analysis:** approximately **0.0521 °C** maximum digital conversion error relative to the ideal linear mapping, established by mathematical enumeration.
- **Implementation:** **533 standard cells**, approximately **13,312 μm²** standard-cell area, and zero setup/hold violating paths in the archived **1 MHz** post-route reports. Remaining fanout and signoff limitations are explained in the project page.

**[Explore the project →](projects/DIC_Sensor_Interface/README.md)** · [RTL source](projects/DIC_Sensor_Interface/src/) · [Testbenches](projects/DIC_Sensor_Interface/tests/vhdl/) · [Implementation reports](projects/DIC_Sensor_Interface/results/)

---

## 03 · Photonic Filter Research

**University of Glasgow · Summer research · July–August 2025**

`MATLAB` · `Transfer Matrix Method` · `Python`

Research training in sampled Bragg grating filters, combining reproduction of established models, parameter exploration, optical-path adjustment, and spectrum visualisation.

[![Archived experimental spectrum of an existing research-group photonic filter sample](projects/EC-4PS-SBG_Photonic%20Filter/assets/experimental-spectrum-1.png)](projects/EC-4PS-SBG_Photonic%20Filter/assets/experimental-spectrum-1.png)

*Experimental spectrum reproduced from my research report. The device was an existing group sample; this figure is not direct quantitative validation of my simulated structure. Original axis labels are retained.*

- **My work:** modified supervisor-provided models to explore grating phase shifts and chirp; participated in optical-path connection and adjustment; processed experimental spectra with Python.
- **Research skills:** interpreting models, investigating unexpected outputs, exploring parameter effects, and communicating methods and limitations.
- **Public materials:** selected archived spectra and an auxiliary plotting example using explicitly synthetic data. Core research code and raw experimental data remain private.

**[Explore the research →](projects/EC-4PS-SBG_Photonic%20Filter/README.md)** · [Synthetic-data plotting example](projects/EC-4PS-SBG_Photonic%20Filter/demo/)

---

## 04 · Embedded Radar and Display

**TDPS · Cyber Racers · Five-person team · 2026**

`C++` · `ESP32-S3 / FreeRTOS` · `UART / I²C` · `SSD1309 OLED`

Radar sensing and onboard visualisation for a dual-MCU autonomous vehicle. My responsibility was the radar subsystem, OLED screen, and processing the data shown on it.

<p align="center">
  <a href="projects/TDPS_Radar_Display/README.md"><img src="projects/TDPS_Radar_Display/assets/oled-radar-display.jpg" alt="TDPS OLED displaying radar distance, angle, and a target marker" width="560"></a>
</p>

*Onboard radar display photographed during the project, reproduced from the team report.*

- **My work:** radar-frame parsing, target distance/angle processing, obstacle-side decision output, and radar/line-status display modes.
- **Design detail:** separate radar and display tasks, with a cached OLED background and page-based target updates.
- **Evidence:** the team report records 20/20 correct static obstacle-side decisions and 19/20 correct integrated display-mode switches; the project page separates these historical results from the supplied source version.

**[Explore the project →](projects/TDPS_Radar_Display/README.md)** · [Selected radar and display source](projects/TDPS_Radar_Display/src/README.md)

---

## 05 · GFET Device Modelling

**Introductory undergraduate research · Four-person team · September 2024**

`Silvaco ATLAS` · `DeckBuild` · `TonyPlot / TonyPlot3D` · `Device Simulation`

An exploratory study of graphene field-effect transistors motivated by biosensing, covering simplified device models, gate/drain bias sweeps, and electrical-result analysis.

[![Archived GFET transfer curves from the undergraduate research report](projects/GFET_Device_Modelling/assets/transfer-characteristics.png)](projects/GFET_Device_Modelling/README.md)

*Simulated transfer characteristics from the team report. These illustrate the investigated model response; biological sensing performance was not demonstrated.*

- **My work:** participated throughout modelling, simulation, and result analysis; reviewed the report, whose main drafting was undertaken by teammates.
- **Technical focus:** mesh and material setup, transfer/output characteristics, effective terminal resistance, and an exploratory thermal investigation.
- **Evidence:** archived report figures and surviving simulation inputs. The project page distinguishes the studied bias range from a validated sensing optimum and explains the unresolved thermal result.

**[Explore the project →](projects/GFET_Device_Modelling/README.md)** · [Model assumptions and literature](projects/GFET_Device_Modelling/technical-notes.md)

---

## Technical toolkit

| Area | Experience |
| --- | --- |
| Digital design | SystemVerilog, Verilog, VHDL; processor datapaths, control, and handshakes |
| Verification | Vivado/XSim, self-checking testbenches, whole-core program simulation |
| Physical implementation | Cadence Innovus; placement, routing, and interpretation of timing/physical checks |
| Device simulation | Silvaco ATLAS/DeckBuild; device setup, bias sweeps, and TonyPlot visualisation |
| Embedded systems | C++, ESP32-S3, FreeRTOS, UART parsing, and OLED visualisation |
| Research computing | MATLAB modelling; Python, pandas, Matplotlib, and Seaborn |

Each project page identifies my contribution, available evidence, and verification limits. Simulation results, mathematical analysis, and physical implementation results are reported separately.

<div align="center">

[GitHub · LaoPenguin](https://github.com/LaoPenguin)

</div>
