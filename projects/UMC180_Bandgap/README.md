[← Portfolio](../../README.md) · 02 / Integrated circuits

# UMC 180 nm bandgap reference test chip

**Full-custom analog layout** · 3.3 V CMOS · 2026

`Cadence Virtuoso` · `ADE L` · `Calibre nmDRC / nmLVS / xRC` · `XStream`

I laid out a two-stage, Miller-compensated op-amp and integrated it into a bandgap reference core supplied by the course partner. I had to fit the amplifier around an existing ground connection while keeping the differential inputs symmetric. With a 1 pF load, post-layout simulation of the amplifier gave **92.86 dB open-loop gain at 10 Hz** and **51.55° phase margin**.

**Awaiting silicon** · I submitted the top-level GDSII to the project team for reticle assembly. All electrical results below come from amplifier simulations.

[Layout](#layout-decisions) · [AC results](#extracted-results) · [Integration](#chip-integration) · [Verification](#verification)

[![Bandgap core with the PNP array on the left and the integrated amplifier at upper right](assets/bandgap-core.jpg)](assets/bandgap-core.jpg)

*The integrated bandgap core. The 3 × 4 PNP array occupies the left half. The four large rectangles at upper right are the amplifier’s compensation capacitors.*

## Layout decisions

### Keep the input pair symmetric

I split each PMOS input transistor into four units and arranged the two groups around a common centroid. Both groups share the same average position in each direction, which reduces sensitivity to first-order process gradients. I routed the inputs out of the center and placed dummy devices at the edges.

<p align="center">
  <img src="assets/input-pair.svg" width="520" alt="Common-centroid PMOS array. Top row D A B B A D, bottom row D B A A B D. A and B are the two input devices and D marks edge dummies.">
</p>

I included the dummy transistors and resistors in the schematic so that layout-versus-schematic (LVS) checks also covered their connections. For Miller compensation, I connected two resistors in series and laid out four parallel metal–insulator–metal capacitors in a 2 × 2 array.

[![Final amplifier layout with the differential pair at left and four Miller capacitors at right](assets/amplifier-layout.jpg)](assets/amplifier-layout.jpg)

*The amplifier’s stepped lower edge leaves room for the parent block’s ground connection.*

<details>
<summary>View the amplifier schematic and dummy devices</summary>

[![Amplifier schematic with edge dummies grouped above the two gain stages](assets/amplifier-schematic.png)](assets/amplifier-schematic.png)

*The upper box contains the dummy devices included in LVS. The lower circuit shows the PMOS differential pair, active load, common-source second stage and compensation network.*

</details>

### Fit the amplifier into the core

A ground connection projected into the rectangular space I had reserved for the amplifier. I left the input pair in place, moved the bias mirror beneath the capacitor array, routed its drain connection on metal 3 and rebuilt the local ground path on metals 1 and 2.

Two irregular spaces remained in the core. I used them for NMOS decoupling capacitors and added both devices to the schematic. This also helped satisfy local diffusion and metal-density requirements.

[![Close-up of the relocated bias mirror and adjacent devices at the stepped block boundary](assets/integration-detail.jpg)](assets/integration-detail.jpg)

*The bias devices fit beneath the left edge of the capacitor array. The matched input rows remain together on the left.*

## Extracted results

I used Calibre xRC to extract resistance, ground capacitance and coupling capacitance from the final amplifier layout, then loaded the DSPF netlist in ADE L. I compared the two input nets to check the symmetry of the routing.

| Extracted quantity | `VIN` | `VIP` |
| --- | ---: | ---: |
| Resistor segments | 25 | 25 |
| Ground C (fF) | 1.60060 | 1.60060 |
| Coupling C (fF) | 3.12988 | 3.12988 |
| **Total C (fF)** | **4.73048** | **4.73048** |

Both nets have the same reported capacitance to the precision shown. The segment count describes the extracted resistor network. Device mismatch and input offset would require separate analysis.

### Schematic and post-layout AC simulations

I held the process corner, supply voltage and **1 pF load** constant. After extraction, unity-gain frequency fell by **1.73%** and phase margin fell by **1.24°**. Open-loop gain at 10 Hz changed by just **−0.0066 dB**.

| Amplifier metric | Pre-layout | Post-layout |
| --- | ---: | ---: |
| Gain at 10 Hz (dB) | 92.8708 | 92.8642 |
| Unity-gain frequency (MHz) | 2.53998 | 2.49607 |
| Phase margin (°) | 52.79 | 51.55 |
| PSRR at 10 Hz (dB) | 117.5887 | 120.4043 |
| CMRR at 10 Hz (dB) | 95.2399 | 95.4376 |

*Project report, §§4.1–4.2. The pre-layout gain uses the corrected 10 Hz waveform reading. This comparison covers one operating condition. It leaves open how the complete reference starts up and drifts with temperature across process and supply variations.*

## Chip integration

The design has three levels. I connected the six-terminal amplifier (`AMP_BG`) inside the reference core (`BG`), then routed the core into the eight-pad test chip (`TOP_BG`). The top level includes ESD cells, power distribution, decoupling and a seal ring.

Two open nets remained after integration. I traced the enable and bias-monitor paths between the core and their pads in Calibre RVE, added the missing metal 4 and via connections, and reran LVS.

<p align="center">
  <a href="assets/test-chip.png"><img src="assets/test-chip.png" width="490" alt="TOP_BG layout showing the core, eight peripheral pads, power grid and outer seal ring"></a>
</p>

*Top-level layout before fabrication. The pads expose power and ground, the two amplifier inputs, amplifier and reference outputs, a bias-current monitor and an enable signal.*

## Verification

Calibre LVS returned **`CORRECT`** at all three levels. The counts below show how many ports, nets and instances matched after device reduction.

| Cell | Ports | Nets | Instances |
| --- | ---: | ---: | ---: |
| `AMP_BG` | 6/6 | 11/11 | 18/18 |
| `BG` | 8/8 | 27/27 | 50/50 |
| `TOP_BG` | 8/8 | 28/28 | 64/64 |

**Design rules.** The chip passed the diffusion and metal-density checks recorded in the project report. The final DRC run still listed pad and seal-ring checks, process notices and items excluded by the course. I reviewed these items separately. Foundry acceptance remains unconfirmed.

**GDSII handoff.** XStream export reported zero errors and zero warnings. I imported the file into a separate library to check the cell hierarchy and reviewed the layer-mapping notices from import. I then sent the checked file to the project team.

*The layout images, schematic and verification counts come from my 2026 project report. The design database, extracted netlist, process files and GDSII remain private.*

---

[← RISC-V processor](../CCIC_Risc%20V_CPU/README.md) · [All projects](../../README.md) · [PT100 sensor interface →](../DIC_Sensor_Interface/README.md)
