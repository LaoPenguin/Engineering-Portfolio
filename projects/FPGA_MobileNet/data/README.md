[← MobileNet on an Artix-7 FPGA](../README.md)

# Measurement notes

The tables contain numeric extracts from the board runs, an RTL memory trace and a separate scheduling study. Run `python -B verify.py` from this folder with Python 3.9 or later. The script checks the medians, paired comparisons, wait fraction, operator cycle totals, rank correlations and weight counts. It needs no board, model files or third-party packages.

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

## Operator profile

[Operator measurements](operators.csv) group the two networks by layer type in the first build that supported both, CSA. PW denotes pointwise convolution. DW3 and DW5 are spatial depthwise kernels. RGB denotes the input stem. CONV3 covers other dense 3 × 3 convolutions. ADD, GAP and FC denote residual addition, global average pooling and the classifier.

All counts except `layer_cycles_sum_30` refer to a single inference. The cycle field sums the measured layer times over 30 images, excluding 17 dispatcher cycles per layer. Adding 30 × 17 × the number of layers recovers the total in [timings.csv](timings.csv). Each operator share uses its own network's total as denominator. The comparison describes the two deployed workloads.

The rank analysis compares the mean cycles saved in each of the 12 rows of [reuse.csv](reuse.csv) with either retained bytes or net read requests avoided. Each layer pair has one vote. Equal values receive average ranks. The coefficients describe these twelve boundaries. Several shapes occur more than once, and the pairs share the same implementation.

## Offline scheduling study

[Schedule summaries](schedules.csv) cover layers 26 and 27 of V4 Conv Small. At each of 14 × 14 positions the first pointwise convolution expands 96 channels to 384, and the second projects 384 channels back to 96. There is no intervening depthwise layer. The spatial batches partition 196 positions in a single image. The total weight footprint is 2 × 96 × 384 = 73,728 bytes, or 2,304 distinct 32-byte words.

| Trace | Scheduling rule |
| --- | --- |
| `fixed` | Two equal spatial batches with 24-bit partial sums. |
| `mixed` | Fuse one batch and store the second expansion. Adapt partial-sum widths. |
| `last-use` | Reclaim each prefix of expanded values once the last consumer has read it. |
| `group-control`, `group-early` | Release weights by group. Compare deferred placement with earlier conversion at one spatial position. |
| `word-control`, `word-early` | Refine release to individual words. Compare the two conversion orders again. |
| `staggered` | Switch four positions at 208 channels and the remaining first-batch positions at 216. Stream four channels at a time. |

The software replays count live input data, intermediate results, retained weights and scratch space. A 64 KiB budget (65,536 bytes) excludes residual storage, bias and quantization tables, width metadata, control and physical alignment. The replay of each schedule checks 75,264 expansion bytes and 18,816 projection bytes on one fixed input. All input vectors are read once, with no recomputation and no intermediate spills.

`words_once` and `words_twice` partition the distinct weight words by read count. `weight_bytes` includes all fetches. `extra_bytes` counts second fetches only. The best listed trace uses 98,304 total bytes of weight reads, with 24,576 repeated bytes. Relative to `fixed`, those two quantities fell by 18.99% and 48.39%, respectively. Multiple design choices change between the endpoints.

The public script checks accounting on these extracts. Replaying the original weight addresses, checking the conditional bound and reproducing timing on the device require the full private deployment. The 64 KiB schedules have no measured FPGA latency.
