# OI 合并到 ACM 的方案说明

## 1. 目标与原则

这次合并以 `/root/acm` 为主仓库，`/root/OI` 保持原样作为历史备份。目标不是原目录的机械镜像，而是形成适合 ICPC 日常训练的检索结构。

分类遵循以下优先级：

1. 一次活动中有多道题、按题号字母作答的内容，优先判定为套题，放入 `contest/<赛事或训练名>/`。
2. 独立存在的题目按解法的主要知识点分类，不再按 OJ 平台分类。OJ 名与题号进入题目目录名。
3. 同时涉及多个知识点时，按决定复杂度或正确性的核心算法分类。例如“树上背包”归 `dp/tree-dp`，而不是同时复制到 `graph`。
4. 无法仅凭旧目录可靠确定主算法时检查源码的数据表示、核心循环和状态定义，不能只按题名或平台猜测。
5. 模板只保留经过整理、接口明确的实现。题解中临时修改的代码不直接冒充模板。

## 2. 目标结构

```text
acm/
├── contest/                 # 整场比赛、VP、模拟赛、校内选拔
├── dp/                      # general / knapsack / tree-dp / interval-dp
├── graph/                   # shortest path / flow / MST / tree algorithms
├── data-structure/          # BIT / segment tree / DSU / persistent structures
├── divide-and-conquer/      # CDQ / centroid / segment-tree divide
├── math/                    # number theory / FFT / combinatorics
├── string/
├── geometry/
├── search/
├── greedy/
├── construction/
├── simulation/
├── randomized/
├── sorting/
├── enumeration/
├── prefix-sum/
└── template/
```

原 ACM 的 `knapsack/` 已归入 `dp/knapsack/`，`treedp/` 已归入 `dp/tree-dp/`；散落的 `vp/` 与 `xidian/pre/2026/` 已分别并入 `contest/Legacy VP/` 和 `contest/Xidian 2026 Selection/`。

## 3. OI Wiki 式专题层级

单题目录采用 OI Wiki 的“领域 / 方法 / 题目”层级，而不是只停留在宽泛的顶层算法名。当前叶子目录包括：

- `dp/{knapsack,interval-dp,tree-dp,state-compression,basic}`；
- `graph/{tree,shortest-path,flow,connectivity,traversal,basic}`，其中树上问题包含 `hld`、`centroid-decomposition`，短路细分为 `dijkstra`、`spfa`、`negative-cycle`，流细分为 `dinic`、`min-cost-flow`；
- `data-structure/{segment-tree,fenwick-tree,disjoint-set,persistent,block,monotonic,balanced-tree,basic}`；
- `divide-and-conquer/{cdq,segment-tree-divide,basic}`；
- `math/{number-theory,polynomial,linear-algebra,basic}`，`string/{trie,ac-automaton,palindrome,basic}`，`geometry/{convex-hull,sweep-line,basic}`；
- `search/{dfs,bfs,binary-search,meet-in-the-middle,basic}`。

`basic/` 不是临时杂项目录，而是本专题的通用方法叶子；只有在题意和实现都不足以可靠落到更专门的方法时使用。比赛内容仍一律留在 `contest/`，不因赛题使用的算法而拆散。

## 4. OI 内容映射

| OI 原位置 | ACM 新位置 | 判定 |
| --- | --- | --- |
| `luogu/动态规划` | `dp` | 单题，沿用明确知识点 |
| `luogu/图论` | `graph` | 单题，去掉平台层 |
| `luogu/数据结构` | `data-structure` | 单题，保留更细题目目录 |
| `luogu/分治` | `divide-and-conquer` | 单题 |
| `luogu/数论`, `luogu/FFT` | `math` | 数学专题合并 |
| `luogu/字符串`, `搜索`, `贪心` | 对应算法目录 | 单题 |
| `luogu/计算几何`, `构造`, `模拟`, `随机化` | 对应算法目录 | 单题 |
| `atcoder/abc*`, `codeforces/Round_*` | `contest` | 一场比赛的多题集合 |
| `luogu/LGR-*`, `luogu/contest` | `contest/Luogu Contests` 等 | 平台比赛套题 |
| `vp`, `test/test-*`, `hterobot/test-*` | `contest` | VP 或历史模拟赛 |
| `西电2026寒假培训/模拟赛` | `contest/Xidian 2026 Winter Training` | 套题 |
| `西电2026寒假培训/深搜`, `贪心` | `search`, `greedy` | 已按知识点组织的单题 |
| `luogu/杂项`, `lyoi`, 零散旧目录 | 根据源码二次分类 | 数据表示只生成候选，核心算法人工确认 |

二次分类已经处理了若干原“杂项”：P1049/P4141 归背包，P1063 归区间 DP，P1196/P3402 归并查集，P2619 归最小生成树，P3714 归点分治，P2482/P5380 归模拟。

随后又对原 `misc` 做了源码级复查并清空该目录。判定规则包括：

- `vector<int> e[]`、`vector<vector<Edge>>`、`head/to/nxt` 只作为图论候选，还要确认存在加边、遍历、最短路或树上递归；
- `vector<vector<int>>` 本身不能判为图论，例如 Blue Mary 使用的是二维矩阵和前缀和；
- 邻接表上的状态转移按核心算法细分，普通 DFS/BFS 归 `graph/traversal`，Dijkstra 归 `graph/shortest-path`，树上状态合并归 `dp/tree-dp`；
- `lowbit`、持久化根、区间修改和单调栈分别归入对应的 `data-structure` 子目录；
- 只有排序扫描、枚举或二维前缀和的题分别进入 `sorting`、`enumeration`、`prefix-sum`。

这轮移动了 U588409、U589134、假期计划、消防车等图题，以及小A的染色、吃树、思维、销毁证据等树形 DP；同时拆出了二维树状数组、可持久化并查集、费用流、单调栈、线段树和矩阵快速幂。完全相同的传送、星战、策略游戏副本按内容哈希去重，不同版本使用 `-oi` 后缀保留。

## 5. 2026 多校场次映射

`/root/vp/old/1..13`、`/root/vp/14`、`14(2)`、`15..19` 共 20 个原场次目录。它们按最早文件时间与正式比赛日期匹配，整理为杭电、牛客各 10 场。旧 13 个目录的创建时间在批量复制时被统一重置为 8 月 11 日，因此使用仍保留的最早修改时间；14 以后使用创建时间，并用比赛日期交叉验证。

| 杭电场次 | 原目录 | 日期 |
| --- | --- | --- |
| `1` | `old/2` | 07-21 |
| `2` | `old/4` | 07-24 |
| `3` | `old/6` | 07-28 |
| `4` | `old/8` | 07-30 |
| `5` | `old/10` | 08-04 |
| `6` | `old/12` | 08-06 |
| `7` | `14(2)` | 08-11 |
| `8` | `15` | 08-13 |
| `9` | `17` | 08-18 |
| `10` | `19` | 08-20 |

| 牛客场次 | 原目录 | 比赛日期 |
| --- | --- | --- |
| `1` | `old/1` | 07-17 |
| `2` | `old/3` | 07-22 |
| `3` | `old/5` | 07-24 |
| `4` | `old/7` | 07-29 |
| `5` | `old/9` | 07-31 |
| `6` | `old/11` | 08-05 |
| `7` | `old/13` | 08-07 |
| `8` | `14` | 08-12 |
| `9` | `16` | 08-14 |
| `10` | `18` | 08-19 |

一个原目录只对应一场比赛，不因其中偶尔出现另一种题号命名而拆出额外场次。目标路径为 `contest/2026杭电多校/<场次>` 和 `contest/2026牛客多校/<场次>`。

## 6. 文件迁移与清理边界

本次迁移保留：

- C/C++ 和 Python 源码；
- 所有 `.in/.out/.ans` 测试数据，包括大数据；
- Markdown、文本、TeX、PDF 题面或题解；
- Excalidraw 算法草图。

本次不迁移：

- ELF/Windows 可执行文件、目标文件和链接产物；
- 性能分析数据；
- `Zone.Identifier`、`.DS_Store`、嵌套 `.vscode`；
- zip/rar 等归档和包管理构建产物。

旧 OI 仓库约有 2216 个已跟踪文件、310 MB，其中 C++ 源码 494 个。旧仓库没有删除，出题工程和未迁入的环境文件仍可追溯；输入输出数据则全部进入 ACM。

按内容哈希核对后，OI 中只有 4 个 C++ 文件未进入 ACM：`hello/hello.cpp`、仓库根测试文件、未完成的后缀数组草稿和 `luogu/testlist.cpp` 题单工具；它们都不是有效题解或可用模板。

## 7. 模板整理依据

编码习惯以 2026 年较新的 ACM 提交和 OI 最近修改为主要样本，优先采用：

- C++23；
- `using namespace std;`；
- 四空格缩进、Allman 风格函数大括号、`main(void)`；
- `cin.tie(nullptr)->sync_with_stdio(false);`；
- 简单题按需引入头文件，复杂模板允许自行改为 `bits/stdc++.h`；
- `long long` 使用 `ll`，常用容器保留 `vi/vvi`；
- 半开区间 `[l, r)` 作为线段树查询接口。

`template/template.cpp` 只承担开题骨架，不再混入具体数据结构。知识点实现拆到子目录，目前包含 DSU、Fenwick、迭代线段树、Dijkstra、Dinic、ModInt、KMP 前缀函数和凸包。旧权值线段树及对拍仍保留，后续可在验证接口后移入 `data-structure/`。

## 8. `.gitignore` 策略

忽略规则从“默认忽略所有无扩展名文件”调整为显式规则，原因是前者会静默漏掉无扩展名脚本和资料。新规则覆盖编译链接产物、单字母竞赛可执行文件、归档、生成答案、性能数据、编辑器元数据、语言缓存与本地临时目录。

`.in`、`.out` 和 `.ans` 不全局忽略：手写样例、正式测试数据及对应输出都需要跟踪，包括大数据。由于默认编译文件 `a.out` 与测试输出扩展名冲突，提交前通过文件类型检查拦截 ELF，而不使用扩展名误伤正常输出。

## 9. 后续维护流程

1. 先判断是单题还是套题。套题直接创建 `contest/<正式赛事名>/`。
2. 单题确定核心算法后创建 `<algorithm>/[OJ-ID] 题目名/`。
3. 主解使用 `a.cpp`；只提交能解释解题过程的输入、题解和对拍程序。
4. 从题解抽取模板时，先去掉题目常量和输入输出，再补最小接口测试。
5. 提交前运行 `git status --ignored`，确认没有二进制进入暂存区；`.in/.out` 大数据应正常保留。
6. 若暂时无法分类，先在工作区确认题意和核心算法，不新建长期存在的 `misc/`；确认后再提交到目标目录。

## 10. Git 历史方案

当前采用“内容合并”：新结构进入 ACM 的一次重组提交，OI 仓库历史继续由 `/root/OI/.git` 保存。这种方式让主仓库历史清晰，也避免将早期 310 MB 的二进制对象带入 ACM。

若未来必须在 ACM 内查询 OI 的逐提交历史，建议先在 OI 仓库建立清理分支并使用 `git filter-repo` 删除二进制与大对象，再以独立历史分支或 subtree 合入。不要直接合并当前 OI Git 对象库，否则即使工作区已经清理，仓库体积仍会显著膨胀。
