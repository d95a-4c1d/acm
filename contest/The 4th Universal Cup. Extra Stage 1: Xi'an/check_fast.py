#!/usr/bin/env python3
"""Fast checker: only verifies validity of output, doesn't check optimality."""
import sys

def is_beautiful(s):
    return all(s[i] != s[i+1] for i in range(len(s)-1))

def can_rearrange_beautiful(counts, n):
    """Can we arrange these counts with no two adjacent?"""
    s = sorted(counts)
    return s[2] <= s[0] + s[1] + 1

def check(inp_lines, out_lines):
    idx = 0
    T = int(inp_lines[0])
    in_pos = 1
    out_pos = 0

    for _ in range(T):
        n = int(inp_lines[in_pos]); in_pos += 1
        s = inp_lines[in_pos].strip(); in_pos += 1
        beautiful = is_beautiful(s)

        verdict = out_lines[out_pos].strip(); out_pos += 1

        if verdict == "Beautiful":
            if not beautiful:
                print(f"ERROR: Beautiful but string isn't: {s}")
                return False
            continue

        if verdict == "Impossible":
            counts = [s.count(c) for c in 'CPW']
            if can_rearrange_beautiful(counts, n):
                # Even with whole string rearrangement it's possible
                # But maybe some boundary makes it impossible?
                # Actually Impossible means no interval works at all
                # For now just check internal condition
                # If whole string can be rearranged, it should be Possible
                print(f"ERROR: Impossible but whole string rearrangement works: {s} counts={counts}")
                return False
            continue

        if verdict == "Possible":
            l, r = map(int, out_lines[out_pos].split()); out_pos += 1
            t = out_lines[out_pos].strip(); out_pos += 1

            if len(t) != n:
                print(f"ERROR: wrong length")
                return False
            if not (1 <= l <= r <= n):
                print(f"ERROR: invalid interval")
                return False

            # Same multiset overall
            if sorted(s) != sorted(t):
                print(f"ERROR: different chars")
                return False

            # Only interval changed
            for i in range(0, l-1):
                if s[i] != t[i]:
                    print(f"ERROR: pos {i+1} changed outside interval")
                    return False
            for i in range(r, n):
                if s[i] != t[i]:
                    print(f"ERROR: pos {i+1} changed outside interval")
                    return False

            # Interval has same multiset
            if sorted(s[l-1:r]) != sorted(t[l-1:r]):
                print(f"ERROR: interval multiset changed")
                return False

            # Beautiful
            if not is_beautiful(t):
                print(f"ERROR: not beautiful: {t}")
                return False
            continue

    return True

if __name__ == "__main__":
    with open(sys.argv[1]) as f:
        inp = f.readlines()
    with open(sys.argv[2]) as f:
        out = f.readlines()
    ok = check(inp, out)
    print("ALL OK" if ok else "FAILED")
