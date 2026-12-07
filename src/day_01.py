import sys
from math import prod

def get_ids(puzzle):
    ids = {}
    for i in puzzle:
        if i not in ids: ids[i] = 0
        ids[i] += 1
    ids = sorted(ids.items(), key=lambda i_n: i_n[1])
    return ids

   
def part_1(puzzle):
    return prod(map(lambda i_n: i_n[0], get_ids(puzzle)[-3:]))

def part_2(puzzle):
    return prod(map(lambda i_n: i_n[0], get_ids(puzzle)[:3]))

# from collections import Counter

# def part_1(puzzle):
#     return prod(map(lambda i_n: i_n[0], Counter(puzzle).most_common(3)))

# def part_2(puzzle):
#     return prod(map(lambda i_n: i_n[0], Counter(puzzle).most_common()[-3:]))

puzzle = list(map(int, sys.stdin.read().strip().splitlines()))

print('part 1:', part_1(puzzle))
print('part 2:', part_2(puzzle))
