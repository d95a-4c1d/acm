# ACM / ICPC 训练仓库

从 OI 题库合并而来的 XCPC 训练仓库。单题按算法分类，整场比赛、VP 和模拟赛统一放在 `contest/`，可复用代码放在 `template/`。

## 目录约定

| 目录 | 内容 |
| --- | --- |
| `contest/` | 正赛、网络赛、选拔赛、Codeforces/AtCoder Round、VP、模拟赛 |
| `dp/` | `knapsack`、`interval-dp`、`tree-dp`、`state-compression`、`basic` |
| `graph/` | `tree`、`shortest-path`、`flow`、`connectivity`、`basic` |
| `data-structure/` | 线段树、树状数组、并查集、可持久化、分块、单调结构、平衡树等 |
| `divide-and-conquer/` | `cdq`、`segment-tree-divide`、`basic` |
| `math/` | `number-theory`、`polynomial`、`linear-algebra`、`basic` |
| `string/`, `geometry/` | 字典树、AC 自动机、回文；凸包、扫描线等 |
| `search/`, `greedy/` | DFS、BFS、二分、折半搜索；贪心 |
| `sorting/`, `enumeration/`, `prefix-sum/` | 排序、枚举、前缀和 |
| `construction/`, `simulation/`, `randomized/` | 构造、模拟、随机化 |
| `template/` | 开题骨架与按知识点拆分的模板 |

单题路径遵循 OI Wiki 的专题层级：先选顶层领域，再选能确定的最细核心方法，例如 `graph/shortest-path/dijkstra/`、`data-structure/segment-tree/`、`search/meet-in-the-middle/`。若题目不能可靠归入某个叶子，才放进本领域的 `basic/`；不以 OJ 或题目名称猜测算法。单题目录推荐命名为 `[OJ-ID] 题目名`。同一题的主解保留为 `a.cpp`，对拍、暴力和不同做法使用 `brute.cpp`、`gen.cpp`、`sol2.cpp` 等可辨识名称。

## 编译

```bash
g++ -std=c++23 -O2 -Wall -Wextra -Wshadow a.cpp
./a < a.in
```

详细的分类依据、迁移范围和后续维护规则见 [MERGE_PLAN.md](MERGE_PLAN.md)，模板索引见 [template/README.md](template/README.md)。

2026 多校按平台和场次整理在 `contest/2026杭电多校/1..10` 与 `contest/2026牛客多校/1..10`。测试用 `.in/.out/.ans` 无论大小均保留。
