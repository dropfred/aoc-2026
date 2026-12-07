import sys
from itertools import product

def mk_cmd(cmd):
    c = cmd[1:-1]
    if c == 'oct':
        return lambda n: int(oct(n)[2:])
    elif c == 'bksp':
        return lambda n: n // 10
    elif c[0] == '*':
        d = int(c[1])
        return lambda n: n * d
    elif c[0] == '/':
        d = int(c[1])
        return lambda n: n // d
    elif len(c) == 4:
        a = c[0]
        b = c[3]
        return lambda n: int(str(n).replace(a, b))
    else:
        d = int(c[0])
        return lambda n: n * 10 + d

def part_1(puzzle):
    cmds = [mk_cmd(cmd) for cmd in puzzle]
    nums = {0}
    for s in range(1, 4):
        for cs in product(cmds, repeat=s):
            n = 0
            for c in cs:
                n = c(n)
            nums.add(n)
    # print(sorted(nums))
    return sum(nums)

def part_2(puzzle):
    cmds = [mk_cmd(cmd) for cmd in puzzle]
    nums = {0}
    while True:
        ns = set()
        for n in nums:
            for c in cmds:
                nn = c(n)
                if nn <= 9999 and nn not in nums:
                    ns.add(nn)
        if len(ns) == 0: break
        nums |= ns
    return sum(nums)

puzzle = sys.stdin.read().strip().split(' ')

print('part 1:', part_1(puzzle))
print('part 2:', part_2(puzzle))
