import sys
from math import prod

def part_1(puzzle):
    forest = list(puzzle.splitlines())
    size = len(forest) # forest is square
    n = 0
    for x in range(0, size - 1):
        for y in range(0, size - 1):
            if forest[y][x] == '#':
                for s in range(1, size - max(x, y)):
                    if forest[y][x + s] == '#' and forest[y + s][x] == '#' and forest[y + s][x + s] == '#':
                        n += 1
    return n

# TODO KO
# https://github.com/edrumm/advent-of-code-2026/blob/master/day3/day3_pt1.py
# https://github.com/edrumm/advent-of-code-2026/blob/master/day3/day3_pt2.py
def part_2(puzzle):
    forest = list(puzzle.splitlines())
    size = len(forest) # forest is square
    n = 0
    test = lambda x, y: False if x < 0 else False if x >= size else False if y < 0 else False if y >= size else forest[y][x] == '#'
    for x in range(0, size - 1):
        for y in range(0, size - 1):
            if forest[y][x] == '#':
                for s in range(1, size - max(x, y)):
                    for i in range(s * 2):
                        nx = s if i <= s else s - i
                        ny = i if i <= s else s
                        # print((x + nx, y + ny), (x + nx - ny, y + nx + ny), (x + -ny, y + nx))
                        if test(x + nx, y + ny) and test(x + nx - ny, y + nx + ny) and test(x + -ny, y + nx):
                            n += 1
    return n

puzzle = sys.stdin.read().strip()

print('part 1:', part_1(puzzle))
print('part 2:', part_2(puzzle))
