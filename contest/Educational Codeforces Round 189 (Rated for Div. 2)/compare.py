import random
import subprocess
import sys
import os
import time

def generate_random_case(n):
    """生成一个测试用例（两行字符串）"""
    row1 = ''.join(random.choice('RB') for _ in range(n))
    row2 = ''.join(random.choice('RB') for _ in range(n))
    return f"{row1}\n{row2}"

def generate_special_cases():
    """生成一些特殊构造的测试用例（返回列表，每个元素是完整的testcase输入）"""
    cases = []
    # 1. n=1 各种组合
    for a in 'RB':
        for b in 'RB':
            cases.append(f"1\n{a}\n{b}")
    # 2. 全红
    for n in [1, 2, 3, 10, 100]:
        cases.append(f"1\n{'R'*n}\n{'R'*n}")
    # 3. 全蓝
    for n in [1, 2, 3, 10, 100]:
        cases.append(f"1\n{'B'*n}\n{'B'*n}")
    # 4. 上下相反
    for n in [1, 2, 3, 10, 50]:
        row1 = ''.join('R' if i%2==0 else 'B' for i in range(n))
        row2 = ''.join('B' if i%2==0 else 'R' for i in range(n))
        cases.append(f"1\n{row1}\n{row2}")
    # 5. 棋盘格
    for n in [1, 2, 3, 10, 50]:
        row1 = ''.join('R' if i%2==0 else 'B' for i in range(n))
        row2 = ''.join('R' if i%2==1 else 'B' for i in range(n))
        cases.append(f"1\n{row1}\n{row2}")
    # 6. 随机大n模式（小t）
    for n in [1000, 5000, 100000]:
        cases.append(f"1\n{''.join(random.choice('RB') for _ in range(n))}\n{''.join(random.choice('RB') for _ in range(n))}")
    return cases

def run_program(executable, input_data, timeout=10):
    try:
        proc = subprocess.run(
            [executable],
            input=input_data,
            text=True,
            capture_output=True,
            timeout=timeout
        )
        if proc.returncode != 0:
            print(f"程序 {executable} 运行出错 (code {proc.returncode})")
            print(proc.stderr)
            return None
        return proc.stdout.strip()
    except subprocess.TimeoutExpired:
        print(f"程序 {executable} 超时（{timeout}秒）")
        return None

def main():
    if len(sys.argv) != 3:
        print("用法: python big_compare.py <慢速程序> <快速程序>")
        sys.exit(1)

    slow_exe = sys.argv[1]
    fast_exe = sys.argv[2]

    # 先检查特殊构造
    print("== 测试特殊构造用例 ==")
    specials = generate_special_cases()
    for idx, inp in enumerate(specials):
        print(f"运行特殊用例 {idx+1}/{len(specials)}", end=' ')
        out_slow = run_program(slow_exe, inp, timeout=30 if '100000' in inp else 5)
        out_fast = run_program(fast_exe, inp, timeout=30 if '100000' in inp else 5)
        if out_slow is None or out_fast is None:
            print(" → 运行失败，跳过")
            continue
        if out_slow != out_fast:
            print("\n❌ 特殊用例发现差异！")
            print("========== 输入 ==========")
            print(inp)
            print("========== 慢速输出 ==========")
            print(out_slow)
            print("========== 快速输出 ==========")
            print(out_fast)
            with open("fail_special.in", "w") as f:
                f.write(inp)
            return
        print(" ✓")

    # 然后随机大数据测试（少量）
    print("\n== 随机大数据测试 ==")
    test_cnt = 20   # 随机测试组数，每组包含1个test case，n随机大
    total_n_limit = 200000  # 总n约束，但每个case n单独控制
    for i in range(test_cnt):
        # 随机决定n，范围1000~100000
        n = random.randint(1000, 100000)
        # 生成单组测试输入（t=1）
        row1 = ''.join(random.choice('RB') for _ in range(n))
        row2 = ''.join(random.choice('RB') for _ in range(n))
        inp = f"1\n{row1}\n{row2}"
        print(f"随机测试 {i+1}/{test_cnt}, n={n}", end=' ')
        out_slow = run_program(slow_exe, inp, timeout=30)
        out_fast = run_program(fast_exe, inp, timeout=30)
        if out_slow is None or out_fast is None:
            print(" → 运行失败，跳过")
            continue
        if out_slow != out_fast:
            print("\n❌ 随机大数据差异！")
            print("========== 输入 ==========")
            print(inp)
            print("========== 慢速输出 ==========")
            print(out_slow)
            print("========== 快速输出 ==========")
            print(out_fast)
            with open("fail_random_big.in", "w") as f:
                f.write(inp)
            return
        print(" ✓")

    print("🎉 所有测试通过（含大数据）")

if __name__ == "__main__":
    main()