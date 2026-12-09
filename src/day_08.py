from collections import namedtuple
import math

Instruction = namedtuple('Instruction', ['type', 'coord', 'from_loc', 'between'])

def process_input(input):
    # """Acquire input data"""
    # with open(filename) as file:
    input = input.read().splitlines()

    for line in input:
        token = line.replace(':', ' ').split()
        if token[0] == 'Seed':
            seed = token[1]
        elif token[1] == 'start':
            start = int(token[2])
        elif token[1] == 'length':
            length = int(token[2])
    return seed, start, length

def get_password():
    password = ''
    for pos in range(start, start + length):
        password += password_ch(pos)
    return password

def password_ch(position):
    while position > len(seed):
        step = min_n_for_sum(position - len(seed))
        string_len = gauss_progression(step) + len(seed)
        pos_into_extension = string_len - position  # from end because reversed
        position = step + pos_into_extension
    ch = seed[position-1]
    return ch

def min_n_for_sum(x:int) -> int:
    if x <= 0:
        return 0
    min_n = (math.isqrt(8 * x - 7) + 1) // 2
    return min_n

def gauss_progression(n:int) -> int:
    return (n * (n + 1)) // 2

#-----------------------------------------------------------------------------------------

import sys

#filename = 'input.txt'
#filename = 'sample.txt'

seed, start, length = process_input(sys.stdin)

#start += 100000000000000

password = get_password()

print()
print('Password:', password)
