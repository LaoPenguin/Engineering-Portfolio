[← MobileNet on an Artix-7 FPGA](../README.md)

# Measurement notes

The tables contain numeric extracts from the board runs and a separate RTL memory trace. Run `python -B verify.py` from this folder with Python 3.9 or later. The script checks the reported medians, paired wins, wait fraction and traffic arithmetic. It needs no board, model files or third-party packages.

## Timing

[Download the paired timings](timings.csv) · [Read the calculation](verify.py)

Each row identifies one of 30 timed images for either MobileNetV2 ImageNet or MobileNetV4 Conv Small. The four builds used the same inputs and integer model **within each network**, on the same Artix-7 board in separate sessions. Five warm-up images preceded each group. The measurements describe these runs on one board.

| Prefix | Configuration |
| --- | --- |
| `csa` | First V4-capable build. One outstanding read. |
| `csb` | Up to 16 outstanding reads. |
| `kl1` | Also processes two reduction terms per lane on selected layers and buffers packed rows for 5 × 5 depthwise convolution. |
| `rl1` | Adds cross-layer storage for 12 V4 layer pairs. V2 bypasses this path. |

- `*_cycles` counts FPGA cycles. Divide by 100,000 for milliseconds at the nominal 100 MHz compute clock.
- `*_e2e_ms` is host wall time in milliseconds through score decoding, including preprocessing, input upload and checks, the inference request, waiting for completion and result transfer. Model loading, diagnostics and file writes are outside this interval. Values are exported to four decimal places.
- `*_wait_cycles` counts each clock with one or more wait signals once. Subtract the two columns per image, average, then divide by the mean total cycles saved. The result describes the counters. Individual wait signals can overlap.
- Compare medians before rounding. The change is the difference of medians. The relative reduction is one minus the later median divided by the earlier median. Count faster pairs directly by image. In particular, 10.969 ms is the difference between the final two V4 host medians. The median of the 30 paired differences is 10.1155 ms.

## Layer pairs

[Download the V4 pair measurements](reuse.csv)

Layer numbers start at zero. Each row joins a pointwise producer to its only consumer, a depthwise convolution with the indicated square kernel. Layer 32 also feeds a residual add at 37, so it still writes to DDR3.

| Fields | Meaning |
| --- | --- |
| `retained_B`, `batches` | Useful INT8 bytes per inference and visits to this pair. The same 25,088-byte buffer serves every visit. |
| `trace_unique_words`, `trace_activation_reads` | Distinct 32-byte input addresses and reads at the consumer, counted from a separate pre-reuse RTL trace. These counts exclude the producer's completion read. |
| `net_reads_saved`, `net_writes_saved` | Change in 32-byte native memory port transactions over both layers, including overhead. Cross-checked against board counters. |
| `board_cycles_saved_mean`, `faster_of_30` | Mean cycle reduction including scheduling, and the number of paired board runs that were faster, for the two layers combined. Other layers can change slightly as memory timing shifts. |

Each eliminated output write had eight useful bytes on a 32-byte port. Read savings include one avoided completion read per pair. Each additional batch costs 11 reads for descriptors, quantization headers and completion. The measured pre-reuse total of 425,789 reads and 249,717 writes falls to 372,543 and 176,805. The 18.68% reduction describes **native port transactions**. DRAM pin activity and energy were outside this measurement.

These extracts omit input images, model parameters, hardware identifiers and raw USB traffic. The summary check cannot rerun the hardware or establish electrical timing compliance.

## Offline scheduling study

I compared two software schedules for consecutive 1 × 1 convolutions at V4 layers 26 and 27. Both operate on a 14 × 14 grid. Reading every dense INT8 weight once costs 96 × 384 + 384 × 96 = 73,728 bytes. Both schedules avoid recomputation and retain intermediate data locally.

| Schedule | Spatial batches | Peak logical bytes | Total weight bytes | Extra weight bytes |
| --- | --- | ---: | ---: | ---: |
| Fuse both batches, fixed 24-bit partial sums | 98 + 98 | 65,448 | 121,344 | 47,616 |
| Fuse one batch, store the other expansion, vary partial-sum widths | 68 + 128 | 65,512 | 104,384 | 30,656 |

I counted 1,488 versus 958 weight words read twice, at 32 bytes per word. Repeated traffic fell by 35.6%, and total weight traffic fell by 14.0%. Both replays matched 75,264 expansion bytes and 18,816 projection bytes on one reference input.

This comparison changes the batch sizes, dataflow and partial-sum representation together. The 64 KiB logical budget (65,536 bytes) excludes residual storage, bias and quantization tables, width metadata, control and physical memory alignment. Its 24-byte margin in the second schedule is too small to infer a physical fit. These schedules have no board timings. The included Python check covers the board tables above, while this section records a separate software experiment.
