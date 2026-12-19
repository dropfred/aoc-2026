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

def part_2(puzzle):
    forest = list(puzzle.splitlines())
    size = len(forest) # forest is square
    n = 0
    test = lambda x, y: False if x < 0 or x >= size or y >= size else forest[y][x] == '#'
    for x in range(0, size - 1):
        for y in range(0, size - 1):
            if forest[y][x] == '#':
                for dx in range(1, size - x):
                    for dy in range(0, size - y):
                        if test(x + dx, y + dy) and test(x - dy, y + dx) and test(x + dx - dy, y + dx + dy):
                            n += 1
    return n

puzzle = sys.stdin.read().strip()

print('part 1:', part_1(puzzle))
print('part 2:', part_2(puzzle))
