# Template

模板按知识点拆分，文件均可单独复制。`template.cpp` 是默认开题文件；其余文件只提供数据结构或算法实现，不绑定题目输入输出。

| 目录 | 内容 |
| --- | --- |
| `data-structure/` | 并查集、树状数组、迭代线段树、权值线段树 |
| `graph/` | Dijkstra、Dinic 最大流、Tarjan 点双连通分量 |
| `math/` | 快速幂、模整数 |
| `string/` | KMP 前缀函数、随机化字符串键哈希、双模前缀哈希 |
| `geometry/` | 整数点、叉积、凸包 |

默认使用 C++23：

```bash
g++ -std=c++23 -O2 -Wall -Wextra -Wshadow a.cpp
```

模板风格以仓库中 2026 年较新的代码为准：`using namespace std`、四空格缩进、`main(void)`、`cin.tie(nullptr)->sync_with_stdio(false)`，简单题优先按需引入标准库头文件。保留 `rep/all/len` 作为常用短写，但知识点模板不依赖宏。

`tests/smoke.cpp` 检查各知识点模板的基本接口，`tests/weighted-segment-tree.cpp` 对权值线段树进行随机对拍。

`string/string-hash.hpp` 用于 `unordered_map<string, T, StringHash>` 或
`unordered_set<string, StringHash>`，按完整字符串计算哈希；种子每次运行初始化一次。
查询需 O(|s|) 时间，容器使用原串判断相等，不要仅用哈希值代替原串。
它不提供子串哈希接口，也不保证恶意输入下的最坏时间复杂度。

`string/prefix-hash.hpp` 提供 `PrefixHash`：O(n) 预处理，
`query(l, r)` 在 O(1) 时间返回子串 `[l, r)` 的双模哈希。
所有对象共享运行时随机基数，支持跨字符串比较；比较时需同时检查长度，仍有碰撞可能。

```cpp
PrefixHash h("ababa"), other("aba");
bool same = h.query(2, 5) == other.query(0, 3); // true
```
