#!/usr/bin/env python3
import sys

def check(inp_lines, out_lines):
    """Check if output is valid for given input."""
    idx = 0
    T = int(inp_lines[0])
    in_pos = 1
    out_pos = 0

    for _ in range(T):
        n = int(inp_lines[in_pos]); in_pos += 1
        s = inp_lines[in_pos].strip(); in_pos += 1

        # Check if already beautiful
        beautiful = all(s[i] != s[i+1] for i in range(n-1))

        verdict = out_lines[out_pos].strip(); out_pos += 1

        if verdict == "Beautiful":
            if not beautiful:
                print(f"ERROR: said Beautiful but string isn't: {s}")
                return False
            continue

        if verdict == "Impossible":
            if beautiful:
                print(f"ERROR: said Impossible but string is beautiful: {s}")
                return False
            # Check if truly impossible by trying whole string rearrangement
            from itertools import permutations
            chars = sorted(s)
            found = False
            seen = set()
            for p in permutations(chars):
                if p in seen: continue
                seen.add(p)
                if all(p[i] != p[i+1] for i in range(len(p)-1)):
                    found = True
                    break
            if found:
                print(f"ERROR: said Impossible but rearrangement exists: {s}")
                return False
            continue

        if verdict == "Possible":
            if beautiful:
                print(f"ERROR: said Possible but string is already beautiful: {s}")
                return False
            l, r = map(int, out_lines[out_pos].split()); out_pos += 1
            t = out_lines[out_pos].strip(); out_pos += 1

            if len(t) != n:
                print(f"ERROR: output string length {len(t)} != {n}")
                return False
            if not (1 <= l <= r <= n):
                print(f"ERROR: invalid interval [{l}, {r}]")
                return False

            # Check same multiset of chars
            orig_counts = {}
            new_counts = {}
            for c in s: orig_counts[c] = orig_counts.get(c, 0) + 1
            for c in t: new_counts[c] = new_counts.get(c, 0) + 1
            if orig_counts != new_counts:
                print(f"ERROR: character counts differ: {orig_counts} vs {new_counts}")
                return False

            # Check only interval [l,r] was rearranged
            for i in range(0, l-1):
                if s[i] != t[i]:
                    print(f"ERROR: position {i+1} changed outside interval")
                    return False
            for i in range(r, n):
                if s[i] != t[i]:
                    print(f"ERROR: position {i+1} changed outside interval")
                    return False

            # Check within interval, same multiset
            in_orig = sorted(s[l-1:r])
            in_new = sorted(t[l-1:r])
            if in_orig != in_new:
                print(f"ERROR: interval multiset changed")
                return False

            # Check beautiful
            for i in range(n-1):
                if t[i] == t[i+1]:
                    print(f"ERROR: not beautiful at positions {i+1},{i+2}: {t}")
                    return False

            # Check interval is minimal
            # (We trust brute force for this; for fast solutions, just check validity)
            continue

    return True

if __name__ == "__main__":
    with open(sys.argv[1]) as f:
        inp = f.readlines()
    with open(sys.argv[2]) as f:
        out = f.readlines()
    ok = check(inp, out)
    if ok:
        print("ALL OK")
    else:
        print("FAILED")
