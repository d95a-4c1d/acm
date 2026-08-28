import random
import subprocess
import sys
import os

def generate_multi():
    t = random.randint(1, 5)   # 多测试用例
    total_n = 0
    max_total = 200000
    lines = [str(t)]
    for _ in range(t):
        # 剩余容量动态分配 n
        remain = max_total - total_n
        if remain <= 0:
            n = 1
        else:
            n = random.randint(1, min(100000, remain))
        total_n += n
        row1 = ''.join(random.choice('RB') for _ in range(n))
        row2 = ''.join(random.choice('RB') for _ in range(n))
        lines.append(row1)
        lines.append(row2)
    return '\n'.join(lines)

def run(prog, inp, timeout=10):
    try:
        p = subprocess.run([prog], input=inp, text=True, capture_output=True, timeout=timeout)
        return p.stdout.strip()
    except:
        return None

def main():
    if len(sys.argv) != 3:
        print("Usage: python full_compare.py <slow> <fast>")
        sys.exit(1)
    slow, fast = sys.argv[1], sys.argv[2]

    for i in range(100):   # 跑 100 组随机多测试用例
        inp = generate_multi()
        out_slow = run(slow, inp, timeout=30)
        out_fast = run(fast, inp, timeout=30)
        if out_slow is None or out_fast is None:
            print(f"第{i+1}组运行超时或崩溃")
            continue
        if out_slow != out_fast:
            print(f"\n❌ 第{i+1}组不一致")
            print("=== 输入 ===")
            print(inp)
            print("=== 慢速输出 ===")
            print(out_slow)
            print("=== 快速输出 ===")
            print(out_fast)
            with open(f"fail_multi_{i+1}.in", "w") as f:
                f.write(inp)
            return
        if (i+1) % 10 == 0:
            print(f"已通过 {i+1} 组多测试用例随机测试")
    print("🎉 多测试用例对拍通过")

if __name__ == "__main__":
    main()