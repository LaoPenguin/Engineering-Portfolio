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
    require(len(rows) == len({r["schedule"] for r in rows}) == 8, "Missing schedule")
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
    for k in ("extra_bytes", "weight_bytes"):
        print("Fixed to staggered reduction", k,
              f"{reduction(D(name['fixed'][k]), D(name['staggered'][k])):.2f}%")
    require(int(name["staggered"]["extra_bytes"]) == 24576, "Staggered replay count")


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
    print("All summary checks passed.")


if __name__ == "__main__":
    main()
