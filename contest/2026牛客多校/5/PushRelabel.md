好的，针对你给出的这份 `PushRelabel` 实现，下面给出完整的**用法说明**，包含类构造、加边、求最大流以及获取最小割等操作。

---

### 1. 类概述

```cpp
struct PushRelabel {
    // 构造函数：传入节点数 n（节点编号从 0 ~ n-1）
    PushRelabel(int n);

    // 添加一条有向边，从 s 到 t，容量为 cap；可选的 rcap 表示反向边的初始容量（用于无向图）
    void addEdge(int s, int t, ll cap, ll rcap = 0);

    // 计算从源点 s 到汇点 t 的最大流，返回最大流值（ll 类型）
    ll calc(int s, int t);

    // 判断节点 a 是否属于源点一侧的最小割集合（在最大流计算后调用）
    bool leftOfMinCut(int a);
};
```

- **流量类型**：`ll` 通常为 `long long`（根据你的代码定义，需自行包含）。
- **节点编号**：从 `0` 开始，因此若节点数为 `n`，有效范围是 `[0, n-1]`。

---

### 2. 使用步骤

#### 2.1 构造对象
```cpp
int n = 100;                // 假设有 100 个节点
PushRelabel pr(n);
```

#### 2.2 添加边
- **有向边**（单向容量）：
  ```cpp
  pr.addEdge(u, v, cap);     // 反向边初始容量默认为 0
  ```
- **无向边**（双向容量均为 cap）：
  ```cpp
  pr.addEdge(u, v, cap, cap); // 等价于两条方向相反的有向边
  ```
- 注意：`addEdge` 内部若 `s == t` 会直接返回（自环被忽略），这是安全的。

#### 2.3 计算最大流
```cpp
int s = 0, t = n - 1;
ll maxflow = pr.calc(s, t);
cout << "最大流 = " << maxflow << endl;
```
- `calc` 返回**最大流值**（正数），也就是从源点能送到汇点的最大净流量。
- 算法执行完毕后，各条边的当前流量保存在 `Edge::f` 中（正向边为正值，反向边为负值或零）。

#### 2.4 获取最小割（可选）
在调用 `calc` 之后，可以使用 `leftOfMinCut` 判断哪些节点属于源点侧：
```cpp
for (int i = 0; i < n; ++i) {
    if (pr.leftOfMinCut(i))
        cout << i << " 在源点一侧" << endl;
}
```
- 最小割的容量即为最大流值，该函数可帮助还原割集。

---

### 3. 重要注意事项

- **节点编号**：所有编号从 0 开始，最大节点编号为 `n-1`。
- **重复调用 `calc`**：同一个对象可以多次调用 `calc`（每次会重置内部状态），但注意 `leftOfMinCut` 仅对最后一次 `calc` 结果有效。
- **获取每条边的流量**：若需要查看具体每条边上的流量，可以通过访问 `g[u]` 中的 `Edge` 结构体，其中 `f` 字段为当前流量（正向边为正，反向边为负）。**最大流值**可直接从 `calc` 返回值获得，无需手动求和。
- **时间复杂度**：该实现使用最高标号 + 间隙优化，实际运行非常快，尤其适合稠密图。

---

### 4. 简单示例

```cpp
#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    int n = 6;
    PushRelabel pr(n);

    // 添加边：源点 0，汇点 5
    pr.addEdge(0, 1, 16);
    pr.addEdge(0, 2, 13);
    pr.addEdge(1, 2, 10);
    pr.addEdge(1, 3, 12);
    pr.addEdge(2, 1, 4);
    pr.addEdge(2, 4, 14);
    pr.addEdge(3, 2, 9);
    pr.addEdge(3, 5, 20);
    pr.addEdge(4, 3, 7);
    pr.addEdge(4, 5, 4);

    ll flow = pr.calc(0, 5);
    cout << "最大流 = " << flow << endl;  // 输出 23

    // 输出最小割源点侧节点
    for (int i = 0; i < n; ++i)
        if (pr.leftOfMinCut(i))
            cout << i << " ";
    cout << endl;  // 输出 0 1 2 4 (根据图不同可能略有差异)
    return 0;
}
```

---

### 5. 内部字段说明（供进阶调试）

- `g`：邻接表，每个 `Edge` 包含 `dest`（目标节点）、`back`（反向边在 `g[dest]` 中的下标）、`f`（当前流量）、`c`（剩余容量）。
- `addFlow` 方法负责推送流量，并维护残余网络和超额流量 `ec`。
- `calc` 返回 `-ec[s]`，因为在算法结束时源点的超额流量取负即为最大流值。

如果你对内部实现有疑问，我可以进一步解释具体某个函数的逻辑。现在按照以上说明即可轻松使用这个最高效的 Push‑Relabel 实现。