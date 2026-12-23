# Memory Traffic in a Shared FPGA Engine for MobileNetV2 and MobileNetV4 Conv Small

**Zhenhuan Shao**<br>
Microelectronic Science and Engineering, University of Electronic Science and Technology of China and University of Glasgow<br>
Undergraduate thesis research report · December 2026

[Full report (PDF)](MobileNet.pdf) · [Offline article and interactive data (HTML)](MobileNet.html) · [Measurements and verification script](data/README.md)

## Abstract

On an eight-lane FPGA engine, depthwise convolutions accounted for 6.89% of the multiply–accumulates in MobileNetV2 and 51.65% of its memory reads. I extended the engine to MobileNetV4 Conv Small to study how the placement of a depthwise operation affects the cost of transferring its input. Retaining intermediate results in a 24.5 KiB store reduced median V4 inference time on the FPGA from 276.039 to 258.935 ms. Two tensors of equal size yielded a 3.32-fold difference in cycles saved. Their consumers made different use of each 32-byte read. Where expansion feeds projection directly, the storage problem shifts to the lifetime of partial sums. A separate software study examines that case under a 64 KiB limit.

## From MobileNetV2 to Conv Small

My first implementation used one bitstream for two MobileNetV2 classifiers. I loaded the 1,000-class ImageNet model, replaced it with a five-class flower classifier, and restored the original model. All 1,000 scores agreed between the two ImageNet runs. On 100 inputs per classifier, all 100,500 output bytes matched their integer references.

The expanded block in [MobileNetV2](https://arxiv.org/abs/1801.04381) filters its widest tensor. [MobileNetV4](https://www.ecva.net/papers/eccv_2024/papers_ECCV/html/5647_ECCV_2024_paper.php) allows a depthwise filter before expansion, after expansion or in both places. Supporting Conv Small required two additional operator paths for dense multichannel 3 × 3 convolutions and 5 × 5 depthwise convolutions.

[![Three residual paths showing where the depthwise filter acts in the deployed networks.](assets/blocks.svg)](assets/blocks.svg)

*Figure 1. At the same 14 × 14 resolution, V2 layer 40 filters 576 channels while V4 layer 25 filters 96. In the third block, layer 32 supplies both a depthwise filter and a later residual addition. The scheduler has to preserve both uses.*

## Board results

I tested both networks on the same Artix-7 XC7A35T at a nominal 100 MHz. Each build used the same 30 timed inputs per network after five warm-ups. The table reports medians. The host interval includes preprocessing, input transfer and checks, inference, polling, score transfer and decoding.

| Cumulative implementation | V2 FPGA (ms) | V4 FPGA (ms) | V4 end to end (ms) | DSP | BRAM36 |
| --- | ---: | ---: | ---: | ---: | ---: |
| CSA · Serial reads | 997.583 | 461.747 | 561.871 | 20 | 24 |
| CSB · Overlapping reads | 896.840 | 389.900 | 489.016 | 20 | 24 |
| K · Paired issue and depthwise row storage | 738.748 | 276.039 | 372.143 | 28 | 24 |
| R · Cross-layer retention | 738.748 | 258.935 | 361.173 | 28 | 31.5 |

Across all four builds, median V4 FPGA time fell by 43.92%. The last change alone saved 17.104 ms (6.20%). V2 bypassed the new path. Its last two medians differ by only 29 cycles, which round to the same value in the table. Final utilization reached 19,428 of 20,800 LUTs. The retention path cost 1,793 LUTs and 7.5 equivalent BRAM36 blocks.

### Which outputs should stay on chip?

At layers 34 and 46, each producer writes 25,088 bytes. The 5 × 5 filter at layer 35 consumes all four channel groups in each returned word. The 3 × 3 filter at layer 47 requests that word four times. Keeping the two outputs on chip saved an average of 29,429 and 97,795 cycles, respectively.

[![Twelve eligible V4 producer and consumer pairs sorted by size, with net reads avoided and measured cycles saved.](assets/reuse.svg)](assets/reuse.svg)

*Figure 2. Across these twelve boundaries, Spearman rank correlation with cycles saved was 0.660 for output size and 0.979 for net reads avoided. Repeated tensor shapes and a shared memory interface limit this comparison to the observed design.*

The twelve pairs removed 53,246 reads and 72,912 writes per inference, an 18.68% reduction in native controller requests. A masked write occupies a full request. They do not measure energy or traffic at the DRAM pins.

### Verifying a tensor that never reaches DDR3

[![Twelve of the 58 V4 outputs stay local. The remaining 46 can be inspected through DDR3.](assets/readback.svg)](assets/readback.svg)

*Figure 3. With retention enabled, old external memory contents could conceal a missing write. In simulation I initialized the layer 42 region with the complement of its expected values. The 18,816 external bytes stayed inverted while layer 43 consumed 2,352 correct local words.*

For one board input, all 1,508,520 accessible V4 bytes matched the reference. RTL simulation captured all 58 layer outputs over 100 inputs and matched 209,181,600 bytes. A separate board test matched all 200,000 final score bytes across 100 inputs per network. In the DDR3 startup simulation, calibration exceeded the 2 ms watchdog and refresh intervals exceeded the model limit during training. Cold-start reliability remains open.

## Ongoing work on two adjacent pointwise layers

In V4 layers 26–27, the expansion and projection are adjacent. Their two weight matrices occupy 73,728 bytes. A schedule can release each weight after its last use, so this footprint alone cannot decide whether a 64 KiB store suffices. Section VI of the report counts the inputs, weights and partial results that must coexist under a specified integer representation.

I then allowed weight rereads and replayed candidate schedules on one fixed input. All compute the same 14,450,688 multiply–accumulates, with no intermediate spills or recomputation. Each reproduces 75,264 expansion bytes and 18,816 projection bytes.

| Schedule | Spatial partition | Peak logical bytes | Total weight reads (B) | Repeated reads (B) |
| --- | ---: | ---: | ---: | ---: |
| Fixed 24-bit sums | 98 + 98 | 65,448 | 121,344 | 47,616 |
| Word-level release | 80 + 116 | 65,536 | 98,624 | 24,896 |
| Four-channel release, staggered switch | 81 + 115 | 65,536 | 98,304 | 24,576 |
| Four-channel release, uniform switch | 81 + 115 | 65,536 | 98,304 | 24,576 |

A uniform switch at 216 channels matched the staggered schedule and reduced the peak of the first batch by 28 bytes. The second batch still filled the entire store. The gain over the 80 + 116 control was just ten 32-byte reads.

An apparent improvement came from running the last 114 positions in isolation. They needed only 24,544 more weight bytes, but the test assumed 49,184 bytes were available at entry. The complete 82 + 114 runs passed on just 48,864 bytes. Section VII examines all 195 spatial splits and shows why **24,576 extra bytes is the minimum under the stated two-batch rules**. Allowing delayed input arrival or unrestricted interleaving changes the problem.

Whether the saving justifies the cost of packing partial sums and serving simultaneous memory accesses remains an engineering question. **The 64 KiB study is a software replay.** It has no measured FPGA latency.

## Research materials

The [data supplement](data/README.md) includes the matched timing rows, operator profiles, layer-pair measurements, fourteen complete schedule summaries and a Python checker. The [article](MobileNet.html) embeds the figures and data for offline reading. The PDF includes the integer arithmetic, the simulation ablation, the storage bound and its assumptions, and the references.

I designed and evaluated the datapath and scheduler using pretrained MobileNet models and a vendor DDR3 controller. I used Codex to assist with RTL, scripts and documentation.

[Return to the engineering portfolio](../../README.md)
