import sys
from math import prod

START = 'r'
WAYPOINTS = 'roygbv'

def part_1(puzzle):
    nws = len(WAYPOINTS)
    # ds = {
    #     ('r', 'o'): 1,
    #     ('r', 'y'): 2,
    #     :
    #     ('r', 'r'): 6,

    #     ('o', 'y'): 1,
    #     ('o', 'g'): 2,
    #     :
    #     ('v', 'v'): 6
    # }
    ds = {}
    for p in range(nws):
        for n in range(1, nws + 1):
            ds[(WAYPOINTS[p], WAYPOINTS[(p + n) % nws])] = n
    c = START
    d = 0
    for wp in puzzle:
        d += ds[(c, wp)]
        c = wp
    return d

def part_2(puzzle):
    nws = len(WAYPOINTS)
    cs = {c: puzzle.count(c) for c in WAYPOINTS}
    s = WAYPOINTS.find(START)
    p = ''
    for i in range(s, s - nws, -1):
        c = WAYPOINTS[i % nws]
        if c in cs: p += c * cs[c]
    return part_1(p)

puzzle = sys.stdin.read().strip()

print('part 1:', part_1(puzzle))
print('part 2:', part_2(puzzle))
