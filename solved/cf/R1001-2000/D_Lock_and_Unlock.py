import sys
from random import randint, shuffle, choice
from math import gcd, sqrt, isqrt, perm, comb, factorial, log2, ceil, floor
from collections import Counter, defaultdict, deque
from functools import lru_cache, reduce, cmp_to_key
from itertools import accumulate, combinations, permutations
from heapq import nsmallest, nlargest, heappushpop, heapify, heappop, heappush
from copy import deepcopy
from bisect import bisect_left, bisect_right
from string import ascii_lowercase, ascii_uppercase
input = lambda: sys.stdin.buffer.readline().decode().rstrip()
inf = float('inf')
I = lambda: input()
II = lambda: int(input())
MII = lambda: map(int, input().split())
LI = lambda: list(input().split())
LII = lambda: list(map(int, input().split()))
GMI = lambda: map(lambda x: int(x) - 1, input().split())
LGMI = lambda: list(map(lambda x: int(x) - 1, input().split()))
yes = lambda: print('YES')
no = lambda: print('NO')
DIR4 = ((-1, 0), (0, 1), (1, 0), (0, -1))
DIR8 = ((-1, 0), (-1, 1), (0, 1), (1, 1), (1, 0), (1, -1), (0, -1), (-1, -1))
MOD = 10 ** 9 + 7

for _ in range(II()):
    n = II()
    a = LII()
    b = sorted(a)
    sm = sum(a)
    points = [b[n // 2], sm // n]
    if n // 2 - 1 >= 0:
        points.append(b[n // 2 - 1])
    if n // 2 + 1 < n:
        points.append(b[n // 2 + 1])
    for i in range(1, 4):
        points.append(sm // n + i)
        points.append(sm // n - i)

    best, ans = inf, inf
    #freq = Counter(a)
    for p in points:
        cnt, cost = 0, 0
        for k in a:
            #cnt += #abs(k - p)
            cost += abs(k - p)

        if cost < ans:
            ans = cost
        # print(p, cost, cnt)
    print(ans, b[-1] - b[0])