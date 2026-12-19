#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <stack>
#include <compare>
#include <tuple>
#include <cassert>
#include <unordered_map>
#include <cstdint>
using namespace std;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define tail(x) x.begin() + 1, x.end()

template <typename T>
using V = vector<T>;

using ll = long long;
using ull = unsigned long long;
using i128 = __int128;
using uint = unsigned int;

template <typename T>
struct V2
{
    T x, y;
    friend bool operator==(V2 u, V2 v) { return u.x == v.x && u.y == v.y; }
    friend V2 operator+(V2 u, V2 v) { return V2{u.x + v.x, u.y + v.y}; }
    friend V2 operator-(V2 u, V2 v) { return V2{u.x - v.x, u.y - v.y}; }
    V2 operator-(void) const { return V2{-x, -y}; }
    i128 dot(V2 u, V2 v) const
    {
        u = u - *this, v = v - *this;
        return i128(u.x) * v.x + i128(u.y) * v.y;
    }
    i128 crs(V2 u, V2 v) const
    {
        u = u - *this, v = v - *this;
        return i128(u.x) * v.y - i128(u.y) * v.x;
    }
    i128 mod2() const { return i128(x) * x + i128(y) * y; }
    i128 dis(V2 v) const { return (*this - v).mod2(); }
    friend ostream &operator<<(ostream &os, V2<T> v)
    {
        return os << v.x << ' ' << v.y, os;
    }
};

using P = V2<ll>;

unordered_map<ull, int> id;

ull key(P p)
{
    return (ull(uint(p.x)) << 32) | uint(p.y);
}

struct CmpYX
{
    bool operator()(P a, P b)
    {
        return a.y != b.y ? a.y < b.y : a.x < b.x;
    }
};

struct CmpAng
{
    P o;
    bool operator()(P a, P b)
    {
        auto c = o.crs(a, b);
        return c != 0 ? c > 0 : o.dis(a) < o.dis(b);
    }
};

V<P> make_convex(V<P> ps)
{
    iter_swap(ps.begin(), max_element(all(ps), CmpYX{}));
    sort(tail(ps), CmpAng{ps[0]});
    V<P> cv;
    for (auto q : ps)
    {
        while (sz(cv) >= 2)
        {
            auto p = cv.back();
            cv.pop_back();
            auto o = cv.back();
            if (o.crs(p, q) > 0)
            {
                cv.push_back(p);
                break;
            }
        }
        cv.push_back(q);
    }
    return cv;
}

bool enclose(P q, const V<P> &ps)
{
    int n = sz(ps);
    if (n < 3)
        return false;
    if (n == 3)
    {
        for (int i = 0; i < n; ++i)
            if (ps[i].crs(ps[(i + 1) % n], q) <= 0)
                return false;
        return true;
    }

    const P &o = ps[0];
    if (o.crs(ps[1], q) <= 0 || o.crs(ps[n - 1], q) >= 0)
        return false;

    int l = 1, r = n - 1;
    while (r - l > 1)
    {
        int m = (l + r) / 2;
        if (o.crs(ps[m], q) >= 0)
            l = m;
        else
            r = m;
    }
    return ps[l].crs(ps[l + 1], q) > 0;
}

template <typename It>
void write_n(It it, int n)
{
    for (int i = 0; i < n; ++i)
    {
        P p = *it++;
        cout << id.at(key(p)) << ' ';
    }
    cout << '\n';
}

struct Solution3
{
    const V<P> &cv;
    Solution3(const V<P> &cv_) : cv(cv_)
    {
        assert(sz(cv) == 3);
    }
    void run(int q_cnt)
    {
        while (q_cnt--)
        {
            int x, y;
            cin >> x >> y;
            P q{x, y};
            if (enclose(q, cv))
                cout << "3\n", write_n(cv.begin(), 3);
            else
                cout << "-1\n";
        }
    }
};

V<P> enclose_trangle(P q, const V<P> &ps)
{
    for (int skip = 0; skip < 4; ++skip)
    {
        V<P> ans;
        ans.reserve(3);
        for (int i = 0; i < 4; ++i)
            if (i != skip)
                ans.push_back(ps[i]);
        if (enclose(q, ans))
            return ans;
    }
    return {};
}

struct Solution5
{
    const V<P> &cv;
    Solution5(const V<P> &cv_) : cv(cv_)
    {
        assert(sz(cv) > 4);
    }
    void run(int q_cnt)
    {
        while (q_cnt--)
        {
            int x, y;
            cin >> x >> y;
            P q{x, y};
            if (cv[0].crs(cv[1], q) <= 0 || cv[0].crs(cv.back(), q) >= 0)
            {
                cout << "-1\n";
                continue;
            }
            int l = 1, r = sz(cv) - 1;
            while (r - l > 1)
            {
                int m = (l + r) / 2;
                if (cv[0].crs(cv[m], q) >= 0)
                    l = m;
                else
                    r = m;
            }
            if (cv[l].crs(cv[r], q) <= 0)
            {
                cout << "-1\n";
                continue;
            }
            V<P> ans;
            if (cv[0].crs(cv[l], q) != 0)
                ans = {cv[0], cv[l], cv[r]};
            else
            {
                ans = enclose_trangle(q, {cv[0], cv[l - 1], cv[l], cv[l + 1]});
                if (ans.empty())
                {
                    // At the diagonal intersection, extend past either neighbor.
                    if (l + 2 < sz(cv))
                        ans = {cv[l - 1], cv[l], cv[l + 2]};
                    else
                        ans = {cv[l - 2], cv[l], cv[l + 1]};
                }
            }
            cout << "3\n";
            write_n(ans.begin(), 3);
        }
    }
};

struct Solution4
{
    const V<P> &cv;
    V<P> center_ans;
    Solution4(const V<P> &cv_) : Solution4(cv_, cv_) {}
    Solution4(const V<P> &cv_, const V<P> &ps) : cv(cv_)
    {
        assert(sz(cv) == 4);
        for (const P &p : ps)
        {
            for (int i = 0; i < 4; ++i)
            {
                if (cv[i].crs(cv[(i + 2) % 4], p) < 0 &&
                    cv[(i + 1) % 4].crs(cv[(i + 3) % 4], p) > 0)
                {
                    center_ans = {p, cv[(i + 2) % 4], cv[(i + 3) % 4]};
                    return;
                }
            }
        }
    }
    void run(int q_cnt)
    {
        const P A = cv[0], B = cv[1], C = cv[2], D = cv[3];
        while (q_cnt--)
        {
            int x, y;
            cin >> x >> y;
            P q{x, y};
            if (!enclose(q, cv))
            {
                cout << "-1\n";
                continue;
            }
            if (A.crs(C, q) != 0 || B.crs(D, q) != 0)
            {
                V<P> ans = enclose_trangle(q, cv);
                cout << "3\n";
                write_n(ans.begin(), 3);
            }
            else if (!center_ans.empty())
            {
                cout << "3\n";
                write_n(center_ans.begin(), 3);
            }
            else
            {
                cout << "4\n";
                write_n(cv.begin(), 4);
            }
        }
    }
};

void solve()
{
    int n, q_cnt;
    cin >> n >> q_cnt;
    V<P> ps(n);
    id.clear();
    id.reserve(n * 2);
    for (int i = 0; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        ps[i] = P{x, y};
        id.emplace(key(ps[i]), i + 1);
    }

    V<P> cv = make_convex(ps);
    if (sz(cv) < 3)
    {
        while (q_cnt--)
        {
            int x, y;
            cin >> x >> y;
            cout << "-1\n";
        }
    }
    else if (sz(cv) == 3)
        Solution3(cv).run(q_cnt);
    else if (sz(cv) == 4)
        Solution4(cv, ps).run(q_cnt);
    else
        Solution5(cv).run(q_cnt);
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}
