#!/usr/bin/env python3
import sys
import collections

def is_beautiful(s):
    for i in range(len(s) - 1):
        if s[i] == s[i + 1]:
            return False
    return True

def check_case(n, s, output_lines):
    """检查一个测试用例的输出，返回错误信息或None"""
    if not output_lines:
        return "输出为空"

    verdict = output_lines[0]

    if verdict == "Beautiful":
        # 检查字符串是否已经是漂亮的
        if not is_beautiful(s):
            return f"字符串{s}不漂亮但输出了Beautiful"
        return None

    elif verdict == "Impossible":
        # 无法验证不可能性，只检查格式
        # 确保没有额外行
        if len(output_lines) != 1:
            return f"Impossible后有多余行"
        return None

    elif verdict == "Possible":
        if len(output_lines) < 3:
            return f"Possible后行数不足，需要至少3行，得到{len(output_lines)}"

        # 解析区间
        try:
            l_str, r_str = output_lines[1].split()
            l, r = int(l_str), int(r_str)
        except:
            return f"区间行格式错误: {output_lines[1]}"

        # 检查区间范围
        if not (1 <= l <= r <= n):
            return f"区间[{l},{r}]超出范围[1,{n}]"

        # 检查区间长度至少为2
        if r - l + 1 < 2:
            return f"区间长度小于2: {r-l+1}"

        # 读取重构字符串
        recon = output_lines[2]
        if len(recon) != n:
            return f"重构字符串长度{len(recon)}不等于n={n}"

        # 检查重构字符串是否漂亮
        if not is_beautiful(recon):
            # 找到相邻相同的位置
            for i in range(n - 1):
                if recon[i] == recon[i + 1]:
                    return f"重构字符串在位置{i+1}-{i+2}有相邻相同字符: {recon[i]}{recon[i+1]}"

        # 检查区间外字符是否相同
        for i in range(1, n + 1):
            if i < l or i > r:
                if recon[i-1] != s[i-1]:
                    return f"位置{i}在区间外但字符不同: 原{s[i-1]}, 重构{recon[i-1]}"

        # 检查区间内字符多重集
        original_interval = s[l-1:r]
        recon_interval = recon[l-1:r]
        if collections.Counter(original_interval) != collections.Counter(recon_interval):
            return f"区间内字符多重集不同\n原区间: {original_interval}\n重构: {recon_interval}"

        # 所有检查通过
        return None

    else:
        return f"未知判决: {verdict}"

def main():
    if len(sys.argv) != 3:
        print("用法: python3 check.py <输入文件> <输出文件>")
        sys.exit(1)

    input_file = sys.argv[1]
    output_file = sys.argv[2]

    # 读取输入
    with open(input_file, 'r') as f:
        input_lines = [line.strip() for line in f if line.strip()]

    if not input_lines:
        print("输入文件为空")
        sys.exit(1)

    T = int(input_lines[0])
    idx = 1
    cases = []

    for _ in range(T):
        if idx >= len(input_lines):
            print(f"测试用例{_+1}: 输入不足")
            sys.exit(1)
        n = int(input_lines[idx]); idx += 1
        if idx >= len(input_lines):
            print(f"测试用例{_+1}: 缺少字符串")
            sys.exit(1)
        s = input_lines[idx]; idx += 1
        if len(s) != n:
            print(f"测试用例{_+1}: 字符串长度{len(s)}不等于n={n}")
            sys.exit(1)
        cases.append((n, s))

    # 读取输出
    with open(output_file, 'r') as f:
        output_lines = [line.rstrip('\n') for line in f]

    # 过滤空行但保留位置信息
    non_empty_output = [line for line in output_lines if line.strip() != '']

    out_idx = 0
    all_pass = True

    for case_idx, (n, s) in enumerate(cases, 1):
        # 收集这个测试用例的输出行
        case_output = []

        if out_idx >= len(output_lines):
            error = f"测试用例{case_idx}: 输出不足"
            print(f"❌ {error}")
            all_pass = False
            break

        verdict = output_lines[out_idx].strip()
        case_output.append(verdict)
        out_idx += 1

        if verdict == "Possible":
            # 需要额外两行
            for _ in range(2):
                if out_idx >= len(output_lines):
                    error = f"测试用例{case_idx}: Possible后行数不足"
                    print(f"❌ {error}")
                    all_pass = False
                    break
                case_output.append(output_lines[out_idx].rstrip('\n'))
                out_idx += 1
            if not all_pass:
                break

        # 检查这个测试用例
        error = check_case(n, s, case_output)
        if error:
            print(f"❌ 测试用例{case_idx}失败: {error}")
            print(f"   输入: n={n}, s={s}")
            print(f"   输出: {case_output}")
            all_pass = False
        else:
            print(f"✓ 测试用例{case_idx}通过")

    # 检查是否有额外输出
    if out_idx < len(output_lines):
        remaining = output_lines[out_idx:]
        if any(line.strip() for line in remaining):
            print(f"❌ 输出有多余内容: {remaining[:5]}{'...' if len(remaining) > 5 else ''}")
            all_pass = False

    if all_pass:
        print("\n✅ 所有测试用例通过！")
        sys.exit(0)
    else:
        print("\n❌ 存在失败用例")
        sys.exit(1)

if __name__ == "__main__":
    main()