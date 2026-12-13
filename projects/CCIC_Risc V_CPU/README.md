[← Portfolio](../../README.md) · 01 / Integrated circuits

# Four-stage RISC-V processor

**CCIC · Southwest China Regional Third Prize** · Two-person team · 2026

`SystemVerilog` · `Vivado` · `XSim` · `RV32I / RV32IM`

I designed the instruction fetch, decode and execute stages of our RV32I competition processor. My teammate implemented the load/store unit and writeback. We designed the architecture and interfaces together and wrote the processor RTL from scratch.

[Architecture](#competition-architecture) · [Pipeline control](#pipeline-control) · [RV32M extension](#rv32m-extension) · [Competition video](videos/rv32i-coe0-demo.mp4)

## Competition architecture

[![RV32I architecture with fetch, decode, execute, load/store, writeback and the peripheral bridge](assets/rv32i-architecture.png)](assets/rv32i-architecture.png)

*The competition design grouped execution and load/store work in the third stage. The register pending table appears at the bottom of the decode block. Open the diagram for the full-resolution signal labels.*

## Pipeline control

### Keeping dependent instructions in order

I implemented a register pending table as a small scoreboard. When an instruction needs a register with an outstanding write, decode checks whether the producing instruction has broadcast the result. A matching broadcast makes the operand available for forwarding. Otherwise, the dependent instruction waits.

A producer tag distinguishes successive writes to the same register. This matters when an older result arrives after a newer instruction has already claimed the destination. I used this mechanism in the in-order core with future extensions in mind.

### Shortening the path back to fetch

The critical path into fetch had high fan-in and fan-out. Routing accounted for much of the delay, so I changed how stalls and readiness propagated between stages. Each stage held its own valid bit and instruction data while the next stage was blocked.

I exercised this control logic with whole-core programs. The project did not include a dedicated backpressure test suite or a controlled before-and-after timing comparison.

## RV32M extension

After the competition, in July 2026, I implemented multiply/divide decoding, both arithmetic units and the backpressure logic that connects them to the pipeline. I also adapted the control and status register (CSR) logic. My teammate added a data-bus FIFO and unified the writeback flush sequence.

| Unit | Implementation |
| --- | --- |
| Multiplier | Registered RTL using the `*` operator, signed and unsigned operand extension, and high or low result selection |
| Divider | Radix-16 iteration with registered divisor multiples, producing four quotient bits per step over eight iterations for a 32-bit operation |
| Writeback interface | Both units hold completed results under backpressure and discard cancelled operations |

## Validation

| Stage | Test and result |
| --- | --- |
| Competition · RV32I | We uploaded a bitstream to the organizer’s virtual board environment. We typically ran at 125 MHz and used 120 MHz in some limiting cases. |
| Extension · RV32IM | I ran whole-core programs containing multiply and divide instructions in Vivado/XSim. |
| Extension · FPGA implementation | I recorded a 150 MHz post-route timing pass in Vivado. The exact RTL revision for this run remains unverified. |

**[Watch or download the RV32I competition run · MP4, 73 MiB](videos/rv32i-coe0-demo.mp4)**

The recording shows the RV32I competition run. The clock settings come from my project notes and recollection. The 150 MHz figure refers only to the later timing analysis. Our tests did not cover a physical board or full ISA compliance. The processor RTL and implementation reports remain private.

---

[All projects](../../README.md) · [UMC 180 nm bandgap test chip →](../UMC180_Bandgap/README.md)
