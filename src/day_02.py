import sys
from math import prod

START = 'r'
WAYPOINTS = 'roygbv'

def part_1(puzzle):
    s = len(WAYPOINTS)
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
    for p in range(s):
        for n in range(1, s + 1):
            ds[(WAYPOINTS[p], WAYPOINTS[(p + n) % s])] = n
    c = START
    d = 0
    for p in puzzle:
        d += ds[(c, p)]
        c = p
    return d

# TODO
def part_2(puzzle):
    # def farthest(p):
    #     i = WAYPOINTS.find(p)
    #     return p + ''.join(reversed(WAYPOINTS[:i])) + ''.join(reversed(WAYPOINTS[i + 1:]))
    # for p in WAYPOINTS:
    #     print(f'farthest({p}) = {farthest(p)}')
    # wps = ''.join(sorted(WAYPOINTS))
    # wps = {}
    # for p in puzzle:
    #     if p not in wps: wps[p] = 0
    #     wps[p] += 1
    # # ds = {}
    # # for p in WAYPOINTS:
    # #     ds[p] = 
    # # ds = ''.join(reversed(WAYPOINTS))
    # c = START
    # d = 0
    # while len(wps) > 0:
    #     pass
    # return d
    pass

puzzle = sys.stdin.read().strip()

print('part 1:', part_1(puzzle))
print('part 2:', part_2(puzzle))
