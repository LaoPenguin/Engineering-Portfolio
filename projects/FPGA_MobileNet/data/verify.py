"""Recompute the figures in the MobileNet case study with Python 3.9+."""

import csv
from decimal import Decimal as D
from pathlib import Path
from statistics import mean, median

HERE = Path(__file__).resolve().parent
BUILDS = ("csa", "csb", "kl1", "rl1")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_table(name):
    with (HERE / name).open(encoding="utf-8", newline="") as src:
        return list(csv.DictReader(src))


def reduction(a, b):
    return (1 - b / a) * 100


def report(times, network, measure):
    rows = [r for r in times if r["network"] == network]
    require(sorted(int(r["image"]) for r in rows) == list(range(30)), "Unpaired runs")
    divisor = 100_000 if measure == "cycles" else 1
    by_build = [[D(r[b + "_" + measure]) / divisor for r in rows] for b in BUILDS]
    require(all(x > 0 for sample in by_build for x in sample), "Nonpositive time")
    ms = [median(sample) for sample in by_build]
    wins = sum(b < a for a, b in zip(by_build[2], by_build[3]))
    delta = ms[2] - ms[3]
    print(network, measure, "medians (ms)", *(f"{v:.3f}" for v in ms))
    print("  first to last", f"{reduction(ms[0], ms[3]):.2f}%",
          " | final step", f"{delta:.3f} ms", f"{reduction(ms[2], ms[3]):.2f}%",
          " | faster pairs", wins, "/ 30")
    return ms, wins


def rank_agreement(x, y):
    """Pearson correlation on midranks, including ties in either variable."""
    def centered(a):
        return [sum(t < v for t in a) + (a.count(v) - len(a)) / 2 for v in a]

    x, y = centered(x), centered(y)
    return sum(a * b for a, b in zip(x, y)) / (
        sum(a * a for a in x) * sum(b * b for b in y)
    ) ** 0.5


def check_profile(times):
    ops = read_table("operators.csv")
    expected = {"V2": (64, 300774272, 6896776), "V4": (58, 186005568, 2091816)}
    for name, (count, macs, nbytes) in expected.items():
        items = [r for r in ops if r["model"] == name]

        def total(field, rows=items):
            return sum(int(r[field]) for r in rows)

        require((total("layers"), total("macs"), total("output_bytes")) ==
                (count, macs, nbytes), "Check operator aggregates")
        runs = [int(r["csa_cycles"]) for r in times if r["network"] == name]
        require(total("layer_cycles_sum_30") + count * 17 * len(runs) == sum(runs),
                "Operator cycles do not reconcile with measured time")
        dw = [r for r in items if r["op"] in ("DW3", "DW5")]
        print(name, "depthwise shares (MAC, reads, cycles)",
              *(f"{100 * total(k, dw) / total(k):.2f}%"
                for k in ("macs", "read_beats", "layer_cycles_sum_30")))


def check_schedules():
    rows = read_table("schedules.csv")
    require(len(rows) == len({r["schedule"] for r in rows}) == 14, "Missing schedule")
    for r in rows:
        require(int(r["batch_a"]) + int(r["batch_b"]) == 196, "Incomplete spatial grid")
        first, second = int(r["words_once"]), int(r["words_twice"])
        require(32 * (first + second) == 2 * 96 * 384, "Weight coverage")
        require(32 * second == int(r["extra_bytes"]) and
                32 * (first + 2 * second) == int(r["weight_bytes"]), "Weight reads")
        require(int(r["peak_bytes"]) <= 65536, "Logical data budget exceeded")
    name = {r["schedule"]: r for r in rows}
    for family in ("word", "group"):
        require(name[family + "-early"]["extra_bytes"] ==
                name[family + "-control"]["extra_bytes"], "Early conversion control")
    for prefix in ("", "eight-"):
        for key in ("peak_bytes", "words_once", "words_twice", "weight_bytes", "extra_bytes"):
            require(name[prefix + "staggered"][key] == name[prefix + "uniform"][key],
                    "Staggered and uniform schedules disagree")
    for k in ("extra_bytes", "weight_bytes"):
        print("Fixed to uniform reduction", k,
              f"{reduction(D(name['fixed'][k]), D(name['uniform'][k])):.2f}%")
    require(int(name["uniform"]["extra_bytes"]) == 24576, "Uniform replay count")
    require(int(name["word-control"]["extra_bytes"]) - int(name["uniform"]["extra_bytes"]) == 320,
            "Check improvement over the 80+116 control")

    def live(g):
        return 115 * (96 + 8 * g) + 49152 - 768 * (g - 1) + 168

    require((live(29), live(30), live(30) - 19 * 8, live(30) - 768) ==
            (65536, 65688, 65536, 64920), "Second-batch occupancy around group 30")
    first_step = 81 * (168 + 163) - 144 + 38656 + 168
    require((first_step, first_step + 256, first_step + 256 - 4 * 81) ==
            (65491, 65747, 65423), "First-batch retirement")
    print("Second batch before release, groups 29 and 30", live(29), live(30) - 152)
    for key in ("panel-26", "panel-27"):
        row = name[key]
        require([int(row[k]) for k in ("batch_a", "batch_b", "peak_bytes", "extra_bytes")] ==
                [82, 114, 65534, 24864], "Missing 82 + 114 control")
        require(32 * int(row["words_once"]) == 48864, "Batch A handoff")
    require(all(int(row["extra_bytes"]) >= 24576 for row in rows),
            "A listed schedule improved on the reported minimum")


def check_cut_arithmetic():
    """Check numerical consequences of the stated cut parameters, not the search."""
    cap, words = 65536, 73728
    budget = words - (24576 - 32)
    require(budget == 49184, "One-word improvement target")
    require(49184 + 24544 == 48864 + 24864 == words, "Incomplete second batch")
    slack_bits = 8 * (cap + 10496 - budget) - 82 * (768 + 1838)
    required = 192 * (384 - 14 * 8) - 32 * (slack_bits // 256)
    slow = cap + 64 * 251 + 16 - 114 * 264
    fast_limit = 53952 + 55552 - budget
    require((slack_bits, required, slow) == (1092, 52096, 51520), "Slowest position")
    require((fast_limit, 996 * 64) == (60320, 63744), "Fastest position")
    require(196 * 2677 - cap * 8 == 404, "Single-read storage excess")
    print("82 + 114 conditional inequalities", slow, "<", required, "and", fast_limit, "<", 996 * 64)


def main():
    times = read_table("timings.csv")
    require(len(times) == 60, "Expected 30 matched input rows per network")
    print("Build order", *BUILDS)
    fpga, f = report(times, "V4", "cycles")
    host, h = report(times, "V4", "e2e_ms")
    v2, v = report(times, "V2", "cycles")
    report(times, "V2", "e2e_ms")
    require(f == h == 30 and v == 15, "Check the final paired comparison")
    require((v2[2] - v2[3]) * 100_000 == 29, "Check the V2 control")
    require([round(x, 3) for x in fpga] == list(map(D, ("461.747", "389.900", "276.039", "258.935"))),
            "The V4 FPGA medians differ from the report")
    require([round(x, 3) for x in host] == list(map(D, ("561.871", "489.016", "372.143", "361.173"))),
            "The V4 end-to-end medians differ from the report")
    v4 = [r for r in times if r["network"] == "V4"]

    def saved(field):
        return mean(D(r["kl1_" + field]) - D(r["rl1_" + field]) for r in v4)

    ratio = 100 * saved("wait_cycles") / saved("cycles")
    print(f"Fewer cycles with at least one wait / cycles saved (means)  {ratio:.1f}%")
    require(round(ratio, 1) == D("90.7"), "Unexpected wait ratio")

    pairs = read_table("reuse.csv")
    require(len(pairs) == 12 and len({r["producer"] for r in pairs}) == 12, "Missing pair")
    for r in pairs:
        require(int(r["consumer"]) == int(r["producer"]) + 1, "Non-adjacent pair")
        size, batches = int(r["retained_B"]), int(r["batches"])
        require(size == 32 * int(r["trace_unique_words"]), "Address coverage")
        require(size == 8 * int(r["net_writes_saved"]), "Masked writes")
        require(int(r["trace_activation_reads"]) + 1 - (batches - 1) * 11
                == int(r["net_reads_saved"]), "Read overhead")
    totals = tuple(sum(int(r[c]) for r in pairs)
                   for c in ("batches", "retained_B", "net_reads_saved", "net_writes_saved"))
    require(totals == (26, 583296, 53246, 72912), "Unexpected reuse totals")
    print("Batches, retained bytes, fewer reads, fewer writes", *totals)
    same_size = {int(r["producer"]): D(r["board_cycles_saved_mean"])
                 for r in pairs if int(r["retained_B"]) == 25_088}
    print(f"Cycles saved at 46-47 / 34-35  {same_size[46] / same_size[34]:.2f}x")
    check_profile(times)
    saves = [D(r["board_cycles_saved_mean"]) for r in pairs]
    for k, rho in (("retained_B", 0.660), ("net_reads_saved", 0.979)):
        value = rank_agreement([int(r[k]) for r in pairs], saves)
        print(f"Spearman correlation with cycles saved, {k}  {value:.3f}")
        require(round(value, 3) == rho, "Recheck rank correlation")
    for net in ("V4", "V2"):
        paired = [D(r["kl1_e2e_ms"]) - D(r["rl1_e2e_ms"])
                  for r in times if r["network"] == net]
        print(net, "paired host reduction (min, median, max in ms)",
              *(f"{f:.4f}" for f in (min(paired), median(paired), max(paired))))
    check_schedules()
    check_cut_arithmetic()
    print("All summary checks passed.")


if __name__ == "__main__":
    main()
