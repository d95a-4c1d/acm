import sys
from functools import lru_cache

def brute(n, m, strs):
    # build trie; node ids 1..tot-1, root = 0
    ch = {}
    nodes = [None]
    for s in strs:
        u = 0
        for c in s:
            key = (u, c)
            v = ch.get(key)
            if v is None:
                v = len(nodes)
                nodes.append(None)
                ch[key] = v
            u = v
    tot = len(nodes)
    childs = [set() for _ in range(tot)]
    for (u, c), v in ch.items():
        childs[u].add(v)
    paths = []
    for s in strs:
        u = 0
        p = []
        for c in s:
            u = ch[(u, c)]
            p.append(u)
        paths.append(p)

    @lru_cache(maxsize=None)
    def dp(i, mask):
        if i == n:
            return 0
        cost = 0
        m2 = mask
        for u in paths[i]:
            if not (m2 >> u) & 1:
                cost += 1
                m2 |= (1 << u)
        best = None
        # prune: while size > m, remove a leaf (all choices)
        def rec(mask, base):
            nonlocal best
            if bin(mask).count('1') <= m:
                v = base + dp(i + 1, mask)
                if best is None or v < best:
                    best = v
                return
            for u in range(tot):
                if (mask >> u) & 1 and not any((mask >> v) & 1 for v in childs[u]):
                    rec(mask & ~(1 << u), base)
        rec(m2, cost)
        return best

    return dp(0, 0)

def main():
    data = sys.stdin.read().split()
    n = int(data[0]); m = int(data[1])
    strs = data[2:2 + n]
    print(brute(n, m, strs))

if __name__ == '__main__':
    main()
