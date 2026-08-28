# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Overview

ACM赛制比赛（XCPC）的练习题整理仓库，用 git 托管以支持多设备同步开发。代码按算法专题分类，每个题目存放在对应分类目录下，目录命名为 `[OJ ID] [题目标题]`。每个解题代码是一个独立的 `.cpp` 文件（通常命名为 `a.cpp`）。

## Code Conventions

- **Language:** C++23 (compiled with g++)
- **Template:** Solutions include common macros and type aliases from `template/template.cpp`:
  - `rep(i, begin, end)` — loop macro
  - `fin(i, v)` — ranged for
  - `fif(i, v, e)` — ranged for with filter
  - `all(v)`, `len(v)` — container helpers
  - `using ll = long long`, `pii`, `vi`, `vvi`
  - `const int INF = 0x3f3f3f3f`
  - `cin.tie(0)->sync_with_stdio(0); cin.exceptions(cin.failbit);`
- Solutions use `using namespace std;` — this is competitive programming code, not production engineering. No `std::` prefix, no header-only/namespace purity concerns.
- Solutions are single-file, self-contained `.cpp` files
- Both `#include <iostream>` + individual headers and `#include<bits/stdc++.h>` styles are used

## Directory Structure

| Directory | Content |
|-----------|---------|
| `treedp/` | Tree DP problems (POI series: P3478, P3523, P3565, P3574, P3576, P3596) |
| `graph/` | Graph theory problems |
| `knapsack/` | Knapsack DP problems |
| `vp/contest/` | Virtual contest solutions |
| `xidian/pre/2026/` | Xidian University选拔赛 solutions |
| `template/` | `template.cpp` — standard starting template |
| `luogu-problem-creator/` | Arch Linux PKGBUILD for a Luogu problem batch-creation tool |

## Build & Run

```bash
# Compile and run a solution
g++ -std=c++23 -O2 -Wall -o a a.cpp && ./a

# Run with input file
./a < input.txt
```

## Git Conventions

- `AC: <OJ ID> <Problem Name>` — accepted solution commit
- `add:` — new feature/tool
- `update:` / `upd` — updates
- `chore:` — maintenance (gitignore, etc.)

## OJ Platforms

Problems are from the **Luogu** platform (洛谷), identified by P-number IDs (e.g., P3523). Many are from the **POI** (Polish Olympiad in Informatics) series.
