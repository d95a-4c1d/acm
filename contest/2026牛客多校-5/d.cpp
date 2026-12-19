#include <cmath>
#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#define int long long
using namespace std;

const double eps = 1e-6;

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
        double y = (a2 * c1 - a1 * c2) / D; // 注意分子顺序
        return make_pair(vec2(x, y), true);
    }

    friend bool operator<(const line &lhs, const line &rhs)
    {
        auto [_, crs] = lhs ^ rhs;
        if (!crs && dot(lhs.normal(), rhs.normal()) > eps)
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