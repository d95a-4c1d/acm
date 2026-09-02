# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Overview

OI 与 XCPC 练习题合并仓库。单题按算法专题分类，套题统一放在 `contest/`。题目目录推荐命名为 `[OJ ID] [题目标题]`，主解通常命名为 `a.cpp`。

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
| `contest/` | 正赛、VP、模拟赛和选拔赛套题 |
| `dp/` | `basic`、`knapsack`、`tree-dp`、`interval-dp`、`state-compression` |
| `graph/` | `tree`、`shortest-path`、`flow`、`connectivity`、`traversal`、`basic` |
| `data-structure/` | `segment-tree`、`fenwick-tree`、`disjoint-set`、`persistent`、`block` 等 |
| `math/`, `string/`, `geometry/` | 按 OI Wiki 的二级专题继续划分 |
| `search/`, `greedy/` | DFS、BFS、二分、折半搜索；贪心单题 |
| `sorting/`, `enumeration/`, `prefix-sum/` | 排序、枚举与前缀和单题 |
| `template/` | 开题骨架及按知识点拆分的模板 |
| `luogu-problem-creator/` | Arch Linux PKGBUILD for a Luogu problem batch-creation tool |

完整目录规则与 OI 合并边界见 `MERGE_PLAN.md`。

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
