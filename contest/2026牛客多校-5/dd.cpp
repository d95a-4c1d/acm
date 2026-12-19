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

    friend bool operator < (const vec2 &lhs, const vec2 &rhs)
    {
        return atan2(lhs.y, lhs.x) < atan2(rhs.y, rhs.x);
    }
};

struct line
{
    int id;
    double a, b, c;

    vec2 normal(void) const { return vec2(a, b); }

    friend pair<vec2, bool> operator ^ (const line &lhs, const line &rhs)
    {
        auto [_, a1, b1, c1] = lhs;
        auto [_, a2, b2, c2] = rhs;

        double D = cross(vec2(a1, b1), vec2(a2, b2));
        if (abs(D) < eps)
            return make_pair(vec2(0, 0), false);

        double x = (b1 * c2 - b2 * c1) / D;
        double y = (a2 * c1 - a1 * c2) / D;   // 注意分子顺序
        return make_pair(vec2(x, y), true);
    }

    friend bool operator < (const line &lhs, const line &rhs) 
    {
        auto [_, crs] = lhs ^ rhs;
        if (!crs)
            return lhs.c < rhs.c;

        return lhs.normal() < rhs.normal();
    }

    bool contain(vec2 p)
    {
        auto [x, y] = p;
        return a * x + b * y + c > -eps;
    }
};

struct Convex
{
    line l1, l2, l3;
    deque<line> ls;
    deque<vec2> ps;

    void insert(line l)
    {
        if (ls.empty())
        {
            ls.push_front(l);
            return;
        }

        if (ps.empty())
        {
            auto [new_p, crs] = l ^ ls.front();
            if (!crs)
            {
                ls.pop_front();
                ls.push_front(l);
                return;
            }

            ls.push_front(l);
            ps.push_front(new_p);
            return;
        }

        erase_if
    }
};

void solve(void)
{
    int n;
    cin >> n;
    Convex cv;
    vector<line> ls(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        auto &[id, a, b, c] = ls[i];
        cin >> a >> b >> c;
        id = i;
    }

    sort(ls.begin(), ls.end());

    for (int i = 1; i <= n; ++i)
        cv.insert(ls[i]);

    if (!cv.ps.empty())
    {
        cout << "NO" << '\n';
        return;
    }

    cout << "YES" << '\n';
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
        {
            if (cross(ls[i].normal(), ls[j].normal()) == 0 && dot(ls[i].normal(), ls[j].normal()))
            {
                cout << 2 << '\n';
                cout << i << ' ' << j << '\n';
                return;
            }
        }

    cout << 3 << '\n';
    cout << cv.l1.id << ' ' << cv.l2.id << ' ' << cv.l3.id << '\n';
}

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
}