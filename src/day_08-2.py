from math import sqrt, ceil

def get_char_at_index(seed: str, idx: int) -> str:
    # idx is zero-based
    if idx < len(seed):
        return seed[idx]
    # Quadratic formula to find the iteration number for this index
    d = sqrt(1 - 4 * -2 * (idx - len(seed) + 1))
    n = ceil((-1 + d) / 2)

    # "local" offset of the target within the chunk added in this iteration
    local_idx = idx - n * (n + 1) / 2

    # Recursive expression for position of character before this iteration
    new_idx = int(len(seed) + 2 * n - n - 1 - 1 - local_idx)
    return get_char_at_index(seed, new_idx)


def get_password(seed: str, start: int, pass_len: int):
    return "".join(get_char_at_index(seed, start + i) for i in range(pass_len))


seed = "pwbtjcvn"
start = 1344
length = 16

print("part 1:", get_password(seed, start - 1, length))
print("part 2:", get_password(seed, start + 100000000000000 - 1, length))
# assert get_password(seed, start - 1, length) == "dceacbed"
# assert get_password(seed, start + 100000000000000 - 1, length) == "edebcaac"
