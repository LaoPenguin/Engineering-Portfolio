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
    print("All summary checks passed.")


if __name__ == "__main__":
    main()
