"""Fights across the roster: each pair of first members a fight of random keys in the port and in Flycast,
compared and its traces deleted, a line each in OUT/summary.txt.

  python -I tools/hunt/roster.py OUT FRAMES [CHAR,CHAR ...]     (default: every character, in pairs)
  ROSTER_SEED: the first fight's seed (100), each next one more
"""
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fight  # noqa: E402
import hunt  # noqa: E402
import menu  # noqa: E402


def main():
    out, frames = os.path.abspath(sys.argv[1]), int(sys.argv[2])
    if len(sys.argv) > 3:
        pairs = [tuple(int(c) for c in p.split(",")) for p in sys.argv[3:]]
    else:
        chars = list(range(48)) if hunt.DC else sorted(menu.PLACE)     # the Dreamcast's grid has them all
        pairs = [(chars[i], chars[(i + len(chars) // 2) % len(chars)]) for i in range(0, len(chars), 2)]
    os.makedirs(out, exist_ok=True)
    for n, pair in enumerate(pairs):
        run = os.path.join(out, "%d_%d" % pair)
        os.makedirs(run, exist_ok=True)
        script = os.path.join(run, "script.txt")
        open(script, "w").write(fight.fight(int(os.environ.get("ROSTER_SEED", "100")) + n, frames, list(pair)))
        hunt.run_port(script, run)
        hunt.run_fc(script, run)
        try:
            report = hunt.compare(run, quiet=True)
        except (OSError, AssertionError) as e:
            report = ["no comparison: %s" % e]
        first = [r for r in report if "obj_mtx" not in r]
        line = "%d,%d: %d differences (%d not obj_mtx)%s" % (pair + (len(report), len(first),
                                                                  (": " + first[0]) if first else ""))
        print(line, flush=True)
        with open(os.path.join(out, "summary.txt"), "a") as f:
            f.write(line + "\n")
            for r in first[:20]:
                f.write("    " + r + "\n")
        for side in ("port", "fc"):
            shutil.rmtree(os.path.join(run, side), ignore_errors=True)


if __name__ == "__main__":
    main()
