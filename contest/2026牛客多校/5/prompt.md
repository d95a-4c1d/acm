# Problem D. 半平面覆盖

**Input file:** standard input  
**Output file:** standard output  
**Time limit:** 1 second  
**Memory limit:** 1024 megabytes  

给定若干组测试数据。每组测试数据中，平面上有 \(n\) 个闭半平面。第 \(i\) 个半平面由三个整数 \(a_i, b_i, c_i\) 描述，包含所有满足

\[
a_i x + b_i y + c_i \ge 0
\]

的点 \((x,y)\)。

对每组测试数据，请选择其中一些半平面，使它们的并集为整个平面。也就是说，任意点 \((x,y)\) 都必须属于至少一个被选择的半平面。

判断是否存在这样的选择方案。若存在，输出选择半平面数量最少的一种方案。

## Input

第一行包含一个整数 \(t\)（\(1 \le t \le 5000\)），表示测试数据组数。

对于每组测试数据，第一行包含一个整数 \(n\)（\(1 \le n \le 5000\)），表示半平面个数。

接下来 \(n\) 行，每行包含三个整数 \(a_i, b_i, c_i\)（\(-10^6 \le a_i, b_i, c_i \le 10^6\)），描述一个半平面。

对于每个 \(i\)，保证 \(a_i\) 和 \(b_i\) 不同时为 0。

保证所有测试数据的 \(n\) 之和不超过 5000。

## Output

对每组测试数据，独立输出答案。

如果不存在合法选择方案，输出一行 `NO`。

否则，第一行输出 `YES`。

第二行输出一个整数 \(k\)，表示被选择半平面的最少数量。

第三行输出 \(k\) 个两两不同的整数，表示被选择半平面的下标。下标在每组测试数据内从 1 开始。

如果存在多种最优答案，输出任意一种即可。

## Example

### Input

```
3
2
1 0 0
-1 0 0
3
1 0 0
1 2 3
0 1 0
3
-1 -1 0
1 0 -1
0 1 -1
-1 -1 -1
1
5
1 0 -100
4 50 -100
1 1 -1000
2 2 -2
-3 -3 6
1
4
-1000000 -1000000 -1000000
2 3 4
1000000 -1000000 1000000
1000000 1000000 -1000000
-1000000 999999 1000000
```

### Output

```
YES
2
1 2
YES
3
1 2 3
NO
YES
2
1 2
YES
4
1 2 3 4
```

## Note

在第一组测试数据中，两个半平面分别为 \(x \ge 0\) 和 \(x \le 0\)，它们的并集为整个平面。

在第二组测试数据中，三个半平面分别为 \(x \ge 0\)、\(y \ge 0\) 和 \(x + y \le 0\)。任意两个都无法覆盖整个平面，但三个一起可以。

在第三组测试数据中，点 \((0,0)\) 不属于任何给定半平面，因此无法覆盖整个平面。

半平面是闭半平面，边界上的点也属于半平面。

样例 2 中，最后两个半平面可以覆盖整个平面，前三个半平面是干扰项，不能构成更小的合法覆盖。

样例 3 用于检验系数接近上界时的精确整数运算。

这是我的代码，通过了96%的测试点，帮我查看哪里有错
```cpp
#include <cmath>
#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#define int long long
using namespace std;

const double eps = 1e-9;

struct vec2
{
    double x, y;

    double mod(void) { return hypot(x, y); }

    friend double cross(const vec2 &lhs, const vec2 &rhs)
    {
        auto [x1, y1] = lhs;
        auto [x2, y2] = rhs;
        return x1 * y2 - x2 * y1;
    }

    friend double dot(const vec2 &lhs, const vec2 &rhs)
    {
        auto [x1, y1] = lhs;
        auto [x2, y2] = rhs;
        return x1 * x2 + y1 * y2;
    }

    friend bool operator<(const vec2 &lhs, const vec2 &rhs)
    {
        return atan2(lhs.y, lhs.x) < atan2(rhs.y, rhs.x);
    }
};

struct line
{
    int id;
    double a, b, c;

    vec2 normal(void) const { return vec2(a, b); }

    friend pair<vec2, bool> operator^(const line &lhs, const line &rhs)
    {
        auto [_, a1, b1, c1] = lhs;
        auto [_, a2, b2, c2] = rhs;

        double D = cross(vec2(a1, b1), vec2(a2, b2));
        if (abs(D) < eps)
            return make_pair(vec2(0, 0), false);

        double x = (b1 * c2 - b2 * c1) / D;
        double y = (a2 * c1 - a1 * c2) / D;
        return make_pair(vec2(x, y), true);
    }

    friend bool operator<(const line &lhs, const line &rhs)
    {
        auto [_, crs] = lhs ^ rhs;
        if (!crs && dot(lhs.normal(), rhs.normal()) > 0)
            return lhs.c < rhs.c;
        return lhs.normal() < rhs.normal();
    }

    bool contain(vec2 p) const
    {
        auto [x, y] = p;
        return a * x + b * y + c > -eps;
    }
};

void yes(int i, int j)
{
    cout << "YES\n2\n"
         << i << ' ' << j << '\n';
}

void yes(int i, int j, int k)
{
    cout << "YES\n3\n"
         << i << ' ' << j << ' ' << k << '\n';
}

void solve(void)
{
    int n;
    cin >> n;
    vector<line> ls(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        auto &[id, a, b, c] = ls[i];
        cin >> a >> b >> c;
        id = i;
    }

    sort(ls.begin() + 1, ls.end());

    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (abs(cross(ls[i].normal(), ls[j].normal())) < eps &&
                dot(ls[i].normal(), ls[j].normal()) < -eps &&
                ls[i].c / ls[i].normal().mod() + ls[j].c / ls[j].normal().mod() > -eps)
            {
                return yes(ls[i].id, ls[j].id);
            }
        }
    }

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            int p = i == n ? 1 : i + 1;
            if (j == i || j == p)
                continue;

            const line l1 = ls[i], l2 = ls[p], l3 = ls[j];
            vec2 n1 = l1.normal(), n2 = l2.normal(), n3 = l3.normal();
            n3.x *= -1, n3.y *= -1;

            if (cross(n1, n2) > eps &&
                cross(n1, n3) > eps &&
                cross(n3, n2) > eps &&
                (l1 ^ l2).second &&
                l3.contain((l1 ^ l2).first))
            {
                return yes(l1.id, l2.id, l3.id);
            }
        }
    }

    cout << "NO\n";
}

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
        solve();
}
```