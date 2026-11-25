"""A hunt script for a fight between the two players: menu.py's start, then each side's keys held for a few
frames at a time, picked at random from SEED.

  python -I tools/hunt/fight.py SEED FRAMES [CHAR1 CHAR2] > SCRIPT    (menu.py: the first members)
"""
import os
import random
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import menu  # noqa: E402

DIRS = ["-", "up", "down", "left", "right", "down+right", "down+left", "up+right"]
BUTTONS = ["lp", "mp", "hp", "lk", "mk", "hk", "lp+lk", "hp+hk"]


def fight(seed, frames, chars=None):
    r = random.Random(seed)
    s = [menu.select(chars).rstrip("\n")]
    left = frames
    while left > 0:
        keys = []
        for _ in range(2):
            k = r.choice(DIRS + BUTTONS + ["-"] * 4)
            if k in BUTTONS and r.random() < 0.3:
                k = r.choice(DIRS[1:]) + "+" + k
            keys.append(k)
        n = r.choice((1, 2, 3, 5, 8, 12))
        s.append("hold %d %s %s" % (n, keys[0], keys[1]))
        left -= n
    return "\n".join(s) + "\n"


if __name__ == "__main__":
    sys.stdout.write(fight(int(sys.argv[1]), int(sys.argv[2]), [int(c) for c in sys.argv[3:5]] or None))
