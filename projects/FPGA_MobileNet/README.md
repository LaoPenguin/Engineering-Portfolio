[← Portfolio](../../README.md) · Undergraduate thesis

# MobileNet on an Artix-7 FPGA

**Programmable INT8 inference for MobileNetV2 and MobileNetV4 Conv Small** · 2026

`Verilog-2001` · `Vivado 2024.2` · `XSim` · `Python` · `DDR3` · `USB`

I designed an INT8 image classifier that runs MobileNetV2 and MobileNetV4 Conv Small on one Artix-7 XC7A35T board. Across four builds, I reduced **median V4 FPGA latency from 461.747 to 258.935 ms** at 100 MHz. The biggest gain came from doing more arithmetic per clock and making fuller use of each memory read.

The last change was a trade-off. Reusing 24.5 KiB on chip saved **17.104 ms** per image at the median, but the host lost direct access to 12 intermediate results. I kept a full-readback build for debugging.

[Four-page report](MobileNet.pdf) · [Architecture](#one-start-command) · [Board results](#board-results) · [Layer reuse](#which-outputs-stay-on-chip) · [Verification](#verification) · [Data and calculations](data/README.md)

## One start command

[![The host loads a model over USB. A scheduler controls eight output lanes and a 24.5 KiB reuse path.](assets/system.svg)](assets/system.svg)

*The host sends 150,528 INT8 bytes for each 224 × 224 RGB image. A single start command runs the network. The green path is active for selected pairs in the V4 performance build.*

I first ran a 1,000-class MobileNetV2 model, loaded a five-class flower classifier, then switched back on the same bitstream. All 1,000 scores from the two ImageNet runs agreed. The FPGA reads a 128-byte descriptor for each layer to find its operation, tensor addresses, dimensions and tile sizes.

I traced the first output of the V2 projection `block_2_project` to check the arithmetic. Its 144 products sum to −85,427. The final tile adds the bias of 77,260 once, giving −8,167, which requantizes to **−5**. An accidental ReLU would erase 34,559 negative values in this layer. All 75,264 outputs matched the integer reference in simulation.

## Board results

[![V4 median FPGA time and end-to-end time across all four builds](assets/latency.svg)](assets/latency.svg)

*The same V4 model, weights and 30 timed images were used for each build, with five warm-ups before each group. Tests ran on one board in separate sessions. [Inspect all 60 paired rows for V2 and V4](data/timings.csv).*

| V4 build | Change from previous build | FPGA median | End-to-end median | FPGA reduction |
| --- | --- | ---: | ---: | ---: |
| CSA | First V4 build, serial reads | 461.747 ms | 561.871 ms | — |
| CSB | Up to 16 outstanding reads | 389.900 ms | 489.016 ms | 15.56% |
| kl1 | Two terms per lane on selected layers and a packed row buffer | 276.039 ms | 372.143 ms | 29.20% |
| rl1 | Cross-layer reuse | **258.935 ms** | **361.173 ms** | **6.20%** |

I converted FPGA cycle counts at the nominal 100 MHz clock. End-to-end timing includes preprocessing, upload, waiting for the board and decoding the returned scores. It excludes loading the model, diagnostics and logging. The **43.92%** overall reduction compares the first and last V4 FPGA medians.

The largest step combined two changes. On 28 pointwise and two 3 × 3 layers, eight lanes issue up to 16 multiply–accumulates per cycle. For six 5 × 5 depthwise layers, a row buffer uses all four 8-byte groups from each 32-byte read. The board comparison measures their combined effect.

The last step reduced FPGA time on **30 of 30 V4 inputs**. End-to-end time also fell on all 30, with a 10.969 ms difference between medians (2.95%). V2 bypasses this new path. Its last two FPGA medians differed by only 29 cycles, both rounding to 738.748 ms.

## Which outputs stay on chip?

I checked both regular and residual consumers before suppressing a DDR3 write. Twelve of the thirteen adjacent pointwise-to-depthwise pairs had a single consumer. Layer 32 also feeds the residual addition at layer 37, so I kept its writeback.

[![Two 25,088-byte maps save 29,429 and 97,795 board cycles because their consumers read differently](assets/reuse.svg)](assets/reuse.svg)

*Each feature map covers 784 distinct 32-byte addresses. In the pre-reuse RTL trace, layer 35 read each once, while layer 47 read each four times. The bars show the measured cycle savings on the board. [Explore the 12 pairs](data/reuse.csv).*

I now count the reads a change can eliminate before ranking pairs by tensor size. Layers 30–31 saved **443,947 cycles** on average. Layers 6–7 saved 174,208 even though their feature map was larger.

Across 26 batches, the same buffer kept 583,296 useful bytes on chip per image. The native memory port saw 53,246 fewer reads and 72,912 fewer writes during computation, an **18.68% reduction in transactions**. Both builds ran 186,005,568 multiply–accumulates. Counting overlapping waits once, fewer wait cycles accounted for 90.7% of the mean cycle reduction.

| After routing at 100 MHz | LUTs | Flip-flops | BRAM36 equivalents | DSPs | Setup / hold slack |
| --- | ---: | ---: | ---: | ---: | ---: |
| kl1 · full readback | 17,635 | 16,650 | 24 | 28 | +0.249 / +0.020 ns |
| rl1 · layer reuse | 19,428 | 17,436 | 31.5 | 28 | +0.231 / +0.030 ns |

The faster build uses 93.40% of the available LUTs. Only 1,372 remain. With that margin and a 2.95% end-to-end improvement from reuse, I would measure upload and completion polling before adding another buffer.

## Verification

[![V4 layer visibility in rl1, with 12 local outputs and 46 readable from DDR3](assets/readback.svg)](assets/readback.svg)

*Each square is one V4 layer, starting at zero. I checked the twelve local outputs at their write ports in simulation.*

| Reuse build | Test | Result against the integer reference |
| --- | --- | ---: |
| Board | V2 ImageNet and V4, 100 images each | 200,000 score bytes matched |
| Board | One V4 image, 46 visible layers | 1,508,520 bytes matched |
| Board | One V2 image, all 64 layers | 6,896,776 bytes matched |
| XSim with behavioral memory | 100 V4 images, all 5,800 layer outputs | 209,181,600 bytes matched |

**Could stale DDR3 data pass the test?** In a post-calibration simulation, I filled the region for layer 42 with the bitwise inverse of the expected output. Layer 43 received all 2,352 local words correctly. The 18,816 bytes in DDR3 stayed inverted.

**Model accuracy.** Matching bytes checks whether the engine reproduced the integer model. In a separate CPU evaluation on 10,000 ImageNetV2 Matched Frequency images, V4 reached 58.64% top-1 with INT8 and 60.96% with FP32. I reused this evaluation set during development.

**Open issue.** In strict DDR3 simulation, calibration took 3.152 ms against a 2 ms deadline, and refresh gaps exceeded the model limit during training. Successful inference after calibration leaves startup timing unresolved.

## Research in progress

I asked how often two consecutive 1 × 1 layers would have to reload weights under a **64 KiB logical data budget**. In V4 layers 26–27, the first layer expands 96 channels to 384 and the next projects them back to 96. I started with two equal batches of 98 spatial positions.

In a second schedule, I processed 68 positions by feeding expanded values directly into the projection, then stored expanded values for the other 128 positions. The new schedule also changed how I stored partial sums. It cut repeated weight reads from 47,616 to **30,656 bytes** in a software replay. Both schedules matched all 94,080 reference bytes. This [offline comparison](data/README.md#offline-scheduling-study) uses a separate memory budget from the FPGA measurements above.

---

My work covered the FPGA datapath, scheduling and verification. I used Codex to assist with RTL, scripts and documentation. The project uses pretrained MobileNet models and a vendor DDR3 controller.

[← All projects](../../README.md) · [PDF](MobileNet.pdf) · [Interactive report for offline use](MobileNet.html) · [Reproduce the calculations](data/README.md)
