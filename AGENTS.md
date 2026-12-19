# Agent Instructions

## 基本要求

- 没有明确指令不要修改任何用户编写的代码。

## 仓库概览

XCPC 训练仓库，目录结构保持扁平：单题统一放在 `problem/`，整场比赛、VP 和模拟赛放在 `problemset/`，暂时无法判断归属的内容放在 `misc/`，可复用代码放在 `template/`。

### 目录约定

| 目录 | 内容 |
| --- | --- |
| `problem/` | 单题；目录名为 `[OJ ID] 题目名`，主解通常为 `a.cpp` |
| `problemset/` | 正赛、网络赛、选拔赛、Codeforces/AtCoder Round、VP、模拟赛；目录名为比赛名 |
| `misc/` | 暂未确定归属的题目、代码片段或无法命名的练习 |
| `template/` | 开题骨架与按知识点拆分的模板 |
| `luogu-problem-creator/` | 洛谷批量建题工具的 Arch Linux PKGBUILD |

从仓库根目录到题目的路径固定为 `category/name/`：

```text
problem/P3523 [POI 2011] DYN-Dynamite/a.cpp
problem/CF79D/a.cpp
problemset/2026杭电多校-1/a.cpp
problemset/Codeforces Round 1124 (Div. 2)/a.cpp
misc/binary-search/a.cpp
```

判定规则：

- 一次活动或比赛中有多道题、按题号或字母作答 → `problemset/`；
- 独立的一道题 → `problem/`；
- 无法判断是单题还是套题，或暂时没有合适名称 → `misc/`。
- 同一题的主解保留为 `a.cpp`；对拍、暴力和不同做法使用 `b.cpp`、`brute.cpp`、`gen.cpp`、`sol2.cpp` 等可辨识名称。
- 一场比赛内部保留原有题号命名，不再按算法专题拆散。
- 测试用 `.in/.out/.ans` 无论大小均保留。

### 编译与运行

```bash
g++ -std=c++23 -O2 -Wall -Wextra -Wshadow a.cpp
./a < a.in
```

目录整理与迁移规则见 [MERGE_PLAN.md](MERGE_PLAN.md)，模板索引见 [template/README.md](template/README.md)。

## 代码约定

- 使用 C++23，通过 g++ 编译。
- 题解通常是独立、自包含的单个 `.cpp` 文件。
- 使用 `using namespace std;`，遵循竞赛代码风格，无需为标准库名称统一添加 `std::`，也不要求改成仅头文件或额外命名空间结构。
- 允许单独包含 `<iostream>` 等标准头文件，也允许使用 `<bits/stdc++.h>`。
- 开题骨架见 `template/template.cpp`，当前提供：
  - `rep(i, begin, end)` 循环宏；
  - `all(v)`、`len(v)` 容器辅助宏；
  - `ll`、`pii`、`vi`、`vvi` 类型别名；
  - `INF = 0x3f3f3f3f`、`LINF = 0x3f3f3f3f3f3f3f3fLL`；
  - `cin.tie(nullptr)->sync_with_stdio(false);` 快速输入输出设置。
- 既有题解可能使用 `fin(i, v)`、`fif(i, v, e)` 等宏，或使用 `cin.exceptions(cin.failbit);`；遵循具体文件已有风格。
- 编译时可显式指定输出名：`g++ -std=c++23 -O2 -Wall -Wextra -Wshadow -o a a.cpp`；运行示例：`./a < input.txt`。

## Git 提交约定

- `AC: <OJ ID> <Problem Name>`：通过的题解。
- `add:`：新增功能或工具。
- `update:` / `upd`：更新。
- `chore:`：维护工作，例如 gitignore。

## 题目来源

仓库包含洛谷（Luogu）的 P 编号题目，例如 P3523，其中包括 POI（波兰信息学奥林匹克）系列；也收录 Codeforces、AtCoder 等平台的题目与比赛。

## 文档维护

- 根目录 `AGENTS.md` 汇总仓库说明与代理工作指令。
- 根目录 `CLAUDE.md` 与 `AGENTS.md` 保持内容完全一致，供 Claude Code 加载。
- `README.md` 保持原样。
- 上文引用的 `MERGE_PLAN.md` 在当前工作区中已删除；目录约定以本文为准。
