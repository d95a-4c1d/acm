#!/usr/bin/env python3
import subprocess
import sys
import random

def run_test(input_data):
    # 运行我的解法
    proc1 = subprocess.run(['./myb'], input=input_data.encode(), capture_output=True)
    if proc1.returncode != 0:
        return f"My solution error: {proc1.stderr.decode()}"

    # 运行暴力解法
    proc2 = subprocess.run(['./brute'], input=input_data.encode(), capture_output=True, timeout=10)
    if proc2.returncode != 0:
        return f"Brute force error: {proc2.stderr.decode()}"

    # 过滤空行
    my_output = [line for line in proc1.stdout.decode().strip().split('\n') if line]
    brute_output = [line for line in proc2.stdout.decode().strip().split('\n') if line]

    # 比较关键部分：是否都是Beautiful/Impossible/Possible
    my_lines = iter(my_output)
    brute_lines = iter(brute_output)

    try:
        while True:
            my_line = next(my_lines)
            brute_line = next(brute_lines)

            # 如果是"Beautiful"或"Impossible"，必须相同
            if my_line in ["Beautiful", "Impossible"]:
                if my_line != brute_line:
                    return f"Difference in verdict!\nInput:\n{input_data}\nMy: {my_line}\nBrute: {brute_line}\nFull my output:\n{proc1.stdout.decode()}\nFull brute output:\n{proc2.stdout.decode()}"

            # 如果是"Possible"，比较区间长度
            elif my_line == "Possible":
                brute_verdict = brute_line
                if brute_verdict != "Possible":
                    return f"My says Possible but brute says {brute_verdict}!\nInput:\n{input_data}\nFull my output:\n{proc1.stdout.decode()}\nFull brute output:\n{proc2.stdout.decode()}"

                # 比较区间
                my_interval = next(my_lines).split()
                brute_interval = next(brute_lines).split()
                my_len = int(my_interval[1]) - int(my_interval[0]) + 1
                brute_len = int(brute_interval[1]) - int(brute_interval[0]) + 1

                if my_len != brute_len:
                    return f"Different interval lengths!\nInput:\n{input_data}\nMy: {my_len} ({my_interval})\nBrute: {brute_len} ({brute_interval})\nFull my output:\n{proc1.stdout.decode()}\nFull brute output:\n{proc2.stdout.decode()}"

                # 跳过重构的字符串行（允许多解）
                next(my_lines)
                next(brute_lines)
            else:
                # 不应该有其他情况
                return f"Unexpected line: {my_line}"

    except StopIteration:
        # 检查两个迭代器是否同时耗尽
        try:
            next(my_lines)
            return f"My output has extra lines!\nInput:\n{input_data}\nMy output:\n{proc1.stdout.decode()}\nBrute output:\n{proc2.stdout.decode()}"
        except StopIteration:
            try:
                next(brute_lines)
                return f"Brute output has extra lines!\nInput:\n{input_data}\nMy output:\n{proc1.stdout.decode()}\nBrute output:\n{proc2.stdout.decode()}"
            except StopIteration:
                # 两个迭代器都耗尽，正常结束
                pass

    return None

    return None

def generate_random_test(seed, max_n=8):
    random.seed(seed)
    colors = ['C', 'P', 'W']

    T = random.randint(1, 5)
    test_cases = []

    for _ in range(T):
        n = random.randint(1, max_n)
        s = ''.join(random.choice(colors) for _ in range(n))
        test_cases.append(f"{n}\n{s}")

    return f"{T}\n" + '\n'.join(test_cases)

def main():
    for seed in range(500):
        if seed % 50 == 0:
            print(f"Testing seed {seed}...")

        input_data = generate_random_test(seed)
        result = run_test(input_data)

        if result:
            print(result)
            # 保存反例
            with open('counterexample.in', 'w') as f:
                f.write(input_data)
            print("Counterexample saved to counterexample.in")
            sys.exit(1)

    print("All tests passed!")

if __name__ == "__main__":
    main()