import random, subprocess, sys
from brute import brute

def gen(seed):
    random.seed(seed)
    n = random.randint(1, 6)
    m = random.randint(1, 8)
    alpha = random.randint(1, 3)
    strs = []
    for _ in range(n):
        L = random.randint(1, 4)
        strs.append(''.join(random.choice('abc'[:alpha]) for _ in range(L)))
    return n, m, strs

def main():
    T = int(sys.argv[1]) if len(sys.argv) > 1 else 500
    bad = 0
    for seed in range(T):
        n, m, strs = gen(seed)
        inp = f"{n} {m}\n" + "\n".join(strs) + "\n"
        exp = brute(n, m, strs)
        r = subprocess.run(['./m'], input=inp, capture_output=True, text=True)
        got = int(r.stdout.strip())
        if got != exp:
            bad += 1
            print(f"MISMATCH seed={seed} n={n} m={m} strs={strs} exp={exp} got={got}")
            if bad > 10:
                break
    if bad == 0:
        print(f"all {T} tests passed")

if __name__ == '__main__':
    main()
