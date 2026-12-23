![Zhenhuan Shao — Engineering Portfolio · Integrated circuits and computer architecture](assets/portfolio.svg)

I’m an undergraduate in the joint Microelectronic Science and Engineering program at the **University of Electronic Science and Technology of China** and the **University of Glasgow**. I focus on digital IC design, computer architecture and AI hardware.

[FPGA thesis](#undergraduate-thesis) · [IC design](#integrated-circuits) · [Research and systems](#research-and-embedded-systems) · [GitHub](https://github.com/LaoPenguin)

## Undergraduate thesis

<table>
  <tr>
    <td width="34%" align="center">
      <a href="projects/FPGA_MobileNet/README.md"><img src="projects/FPGA_MobileNet/assets/cover.svg" width="360" alt="The depthwise filter follows expansion in MobileNetV2 and precedes it in a MobileNetV4 Conv Small block."></a>
    </td>
    <td valign="middle">
      <p><strong><a href="projects/FPGA_MobileNet/README.md">Memory Traffic in a Shared FPGA Engine for MobileNetV2 and MobileNetV4 Conv Small</a></strong><br>
      <sub>Digital design &nbsp;·&nbsp; 2026 &nbsp;·&nbsp; Verilog / Vivado / Python</sub></p>
      <p>Depthwise layers accounted for 6.89% of the multiply–accumulates in MobileNetV2 but issued 51.65% of the reads. I extended the engine to V4 Conv Small to study which intermediate results were worth keeping on chip. Across four implementations, median V4 inference time on the same Artix-7 fell from 461.747 to 258.935 ms.</p>
      <a href="projects/FPGA_MobileNet/MobileNet.pdf">Research report (PDF)</a> &nbsp;·&nbsp; <a href="projects/FPGA_MobileNet/README.md#board-results">Board results</a> &nbsp;·&nbsp; <a href="projects/FPGA_MobileNet/data/README.md">Data and calculations</a>
    </td>
  </tr>
</table>

## Integrated circuits

<table>
  <tr>
    <td width="34%" align="center">
      <a href="projects/CCIC_Risc%20V_CPU/README.md"><img src="projects/CCIC_Risc%20V_CPU/assets/rv32i-architecture.png" width="360" alt="Four-stage RV32I processor and its peripherals"></a>
    </td>
    <td valign="middle">
      <p><strong>01 &nbsp; <a href="projects/CCIC_Risc%20V_CPU/README.md">RISC-V processor</a></strong><br>
      <sub>CCIC &nbsp;·&nbsp; 2026 &nbsp;·&nbsp; SystemVerilog / Vivado</sub></p>
      <p>I designed fetch, decode and execute for our four-stage RV32I core. We won the <strong>Southwest China Regional Third Prize</strong>. I later added a multiplier and a radix-16 divider.</p>
      <a href="projects/CCIC_Risc%20V_CPU/README.md#pipeline-control">Pipeline control</a> &nbsp;·&nbsp; <a href="projects/CCIC_Risc%20V_CPU/videos/rv32i-coe0-demo.mp4">Video</a>
    </td>
  </tr>
  <tr>
    <td width="34%" align="center">
      <a href="projects/UMC180_Bandgap/README.md"><img src="projects/UMC180_Bandgap/assets/bandgap-core.jpg" width="360" alt="Bandgap core with the custom op-amp at upper right"></a>
    </td>
    <td valign="middle">
      <p><strong>02 &nbsp; <a href="projects/UMC180_Bandgap/README.md">UMC 180 nm bandgap test chip</a></strong><br>
      <sub>Analog layout &nbsp;·&nbsp; 2026 &nbsp;·&nbsp; Virtuoso / Calibre</sub></p>
      <p>I integrated my op-amp layout into a supplied bandgap core. The amplifier’s post-layout simulation gave <strong>92.86 dB gain</strong> and <strong>51.55° phase margin</strong>. I submitted the GDSII for reticle assembly and am awaiting silicon.</p>
      <a href="projects/UMC180_Bandgap/README.md#extracted-results">AC results</a> &nbsp;·&nbsp; <a href="projects/UMC180_Bandgap/README.md#chip-integration">Chip layout</a>
    </td>
  </tr>
  <tr>
    <td width="34%" align="center">
      <a href="projects/DIC_Sensor_Interface/README.md"><img src="projects/DIC_Sensor_Interface/assets/digital-layout.png" width="360" alt="Routed digital sensor-interface layout in Innovus"></a>
    </td>
    <td valign="middle">
      <p><strong>03 &nbsp; <a href="projects/DIC_Sensor_Interface/README.md">PT100 digital sensor interface</a></strong><br>
      <sub>DIC &nbsp;·&nbsp; 2026 &nbsp;·&nbsp; VHDL / Verilog / Innovus</sub></p>
      <p>I took a <strong>533-cell</strong> digital block from RTL through routing. Its Q12 conversion deviates by at most <strong>0.0521 °C</strong> from the ideal mapping across 869 ADC codes.</p>
      <a href="projects/DIC_Sensor_Interface/src/">RTL</a> &nbsp;·&nbsp; <a href="projects/DIC_Sensor_Interface/tests/vhdl/">Testbenches</a> &nbsp;·&nbsp; <a href="projects/DIC_Sensor_Interface/results/">Reports</a>
    </td>
  </tr>
</table>

## Research and embedded systems

<table>
  <tr>
    <td width="34%" align="center">
      <a href="projects/EC-4PS-SBG_Photonic%20Filter/README.md"><img src="projects/EC-4PS-SBG_Photonic%20Filter/assets/experimental-spectrum-1.png" width="360" alt="Measured spectrum from an existing Glasgow filter sample"></a>
    </td>
    <td valign="middle">
      <p><strong>04 &nbsp; <a href="projects/EC-4PS-SBG_Photonic%20Filter/README.md">Sampled Bragg grating filters</a></strong><br>
      <sub>University of Glasgow &nbsp;·&nbsp; 2025 &nbsp;·&nbsp; MATLAB / Python</sub></p>
      <p>I varied phase-shift placement and chirp in a transfer-matrix model, helped align the optical path and plotted spectra from two existing lab samples.</p>
      <a href="projects/EC-4PS-SBG_Photonic%20Filter/README.md#experimental-spectra">Spectra</a> &nbsp;·&nbsp; <a href="projects/EC-4PS-SBG_Photonic%20Filter/demo/">Synthetic demo</a>
    </td>
  </tr>
  <tr>
    <td width="34%" align="center">
      <a href="projects/TDPS_Radar_Display/README.md"><img src="projects/TDPS_Radar_Display/assets/oled-radar-display.jpg" width="360" alt="Onboard OLED with radar position and distance readout"></a>
    </td>
    <td valign="middle">
      <p><strong>05 &nbsp; <a href="projects/TDPS_Radar_Display/README.md">Vehicle radar and OLED display</a></strong><br>
      <sub>TDPS &nbsp;·&nbsp; 2026 &nbsp;·&nbsp; C++ / ESP32-S3 / FreeRTOS</sub></p>
      <p>I built the radar parser, turn-request logic and OLED display. Our team recorded <strong>20/20</strong> correct static decisions and <strong>19/20</strong> successful display switches.</p>
      <a href="projects/TDPS_Radar_Display/src/README.md">C++ source</a> &nbsp;·&nbsp; <a href="projects/TDPS_Radar_Display/README.md#prototype-tests">Test results</a>
    </td>
  </tr>
  <tr>
    <td width="34%" align="center">
      <a href="projects/GFET_Device_Modelling/README.md"><img src="projects/GFET_Device_Modelling/assets/transfer-characteristics.png" width="360" alt="Simulated current versus gate voltage at four drain biases"></a>
    </td>
    <td valign="middle">
      <p><strong>06 &nbsp; <a href="projects/GFET_Device_Modelling/README.md">Graphene FET bias study</a></strong><br>
      <sub>Undergraduate research &nbsp;·&nbsp; 2024 &nbsp;·&nbsp; Silvaco ATLAS</sub></p>
      <p>I helped build 2D and 3D models and swept gate and drain voltages. We examined the current minima and studied a <strong>0.5–1.2 V</strong> gate-bias range.</p>
      <a href="projects/GFET_Device_Modelling/README.md#bias-sweeps">Bias sweeps</a> &nbsp;·&nbsp; <a href="projects/GFET_Device_Modelling/technical-notes.md">Model notes</a>
    </td>
  </tr>
</table>

<details>
<summary><strong>Tools and methods by area</strong></summary>

| Area | Experience |
| --- | --- |
| Digital design | SystemVerilog, Verilog and VHDL, pipeline control, fixed-point arithmetic |
| Verification | Vivado, XSim, whole-core program simulation and self-checking testbenches |
| Physical implementation | Innovus placement, routing and static timing reports |
| Analog ICs | Virtuoso layout, Calibre DRC, LVS and xRC, ADE L, DSPF and GDSII |
| Device modeling | Silvaco ATLAS, DeckBuild, TonyPlot and TonyPlot3D |
| Embedded systems | ESP32-S3, C++, FreeRTOS, UART and I²C |
| Research computing | MATLAB, Python, pandas, Matplotlib and Seaborn |

</details>
