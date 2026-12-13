[← Portfolio](../../README.md) · 03 / Integrated circuits

# PT100 digital sensor interface

**Design of Integrated Circuits** · Six-person team · 2026

`VHDL` · `Verilog` · `Vivado` · `Cadence Innovus`

I took the digital subsystem from VHDL and self-checking testbenches through Verilog conversion, placement and routing. It converts a 10-bit ADC reading to temperature, flags out-of-range inputs and sends a 16-bit serial frame. The routed block uses **533 standard cells**.

[VHDL](src/vhdl/rtl/) · [Verilog](src/verilog/) · [Testbenches](tests/vhdl/) · [Implementation reports](results/)

## Digital architecture

[![Five RTL blocks for conversion control, calibration, timing, alarm and serial output](assets/digital-top-rtl.png)](assets/digital-top-rtl.png)

*Vivado RTL view. The controller requests a conversion every 10 seconds. The serial output carries the temperature and device ID, least significant bit first.*

I designed the digital controller, calibration unit, clock divider, alarm and serializer. I also specified the ADC handshake. The digital side requests a conversion, then captures the result when the completion signal arrives. The ADC team implemented the synchronization and internal busy/load logic on its side. My digital teammate contributed to the report, which I reviewed.

## Fixed-point calibration

The course specified a linear calibration. I derived the slope from the endpoints, **−20 °C at code 78** and **+80 °C at code 946**. I chose 12 fractional bits after estimating the precision and hardware cost of different word lengths. Clamping keeps the reported temperature within the calibrated range while separate flags preserve the underflow or overflow condition.

The [calibration RTL](src/verilog/Calibration_Unit.v) uses a Q12 coefficient of 4719, the nearest integer to 1000 × 4096 / 868. Adding 2048 before the right shift rounds the result to the nearest tenth of a degree.

```text
x = clamp(c, 78, 946) - 78
scaled = x * 4719 + 2048
tenths = (scaled >> 12) - 200
temperature_C = tenths / 10.0
```

Across all **869 valid codes**, mathematical enumeration gives a maximum absolute error of **0.052074 °C** relative to the ideal linear mapping. At code 936 the ideal value is 78.847926 °C and the fixed-point output is 78.9 °C. This calculation covers digital rounding and coefficient error. It excludes sensor and analog front-end error.

[![Calibration waveform showing captured ADC codes, signed outputs, range flags and completion pulses](assets/calibration-simulation.png)](assets/calibration-simulation.png)

*The [calibration testbench](tests/vhdl/tb_Calibration_Unit.vhd) runs eight representative cases. Changing the input immediately after capture tests whether the block retains the intended code.*

## Verification

I wrote the coursework design in VHDL and converted it to Verilog for physical implementation. I compared both versions using the same testbenches. The comparison covered simulated cases, without formal equivalence checking.

[![Top-level simulation of ADC requests, completion pulses, serial frames and alarms](assets/digital-top-simulation.png)](assets/digital-top-simulation.png)

*The [top-level testbench](tests/vhdl/tb_Digital_Top.vhd) models ADC responses with varying latency and accelerates the update interval. The project also included ADC–digital subsystem simulation. The power supply and instrumentation amplifier remained outside the integrated test.*

## Physical implementation

[![Innovus view of the placed and routed digital block and its power distribution](assets/digital-layout.png)](assets/digital-layout.png)

*The Innovus layout covers the digital block. The ADC and analog front end are separate.*

| Digital block at 1 MHz | Post-route result |
| --- | ---: |
| [Worst setup slack](results/phase1_2_setup_summary.rpt) | +871.255 ns · 0 failing paths |
| [Worst hold slack](results/phase1_3_hold_summary.rpt) | +1.194 ns · 0 failing paths |
| [Standard-cell area](results/area/phase1_4_report_area.rpt) | 13,311.693 µm² · 533 cells |
| [Geometry](results/drc_geometry/phase1_6_verify_geometry.rpt), [connectivity](results/drc_geometry/phase1_6_verify_connectivity.rpt) and [antenna](results/drc_geometry/phase1_7_antenna_summary.rpt) | 0 reported violations |

The setup report still flags excessive fanout. The course flow omitted [dedicated clock-tree synthesis](results/clock/phase1_8_ccopt_clock_tree_status.rpt), and the project does not establish clock skew, full foundry DRC or LVS signoff.

### Reading the source

For VHDL-2008 simulation, compile the [constants package](src/vhdl/pkg/) first, then the [RTL](src/vhdl/rtl/) and the selected [testbench](tests/vhdl/). The benches use `std.env.finish`. The [Verilog implementation](src/verilog/) uses the same calibration constants.

---

[← UMC 180 nm bandgap test chip](../UMC180_Bandgap/README.md) · [All projects](../../README.md) · [Bragg grating filters →](../EC-4PS-SBG_Photonic%20Filter/README.md)
