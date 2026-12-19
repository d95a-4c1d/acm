#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <iomanip>
using namespace std;

using ll = long long;
using dbl = double;
const dbl PI = acos(-1);
const dbl EPS = 1e-7;

template <typename T>
struct vec2
{
    T x, y;
    dbl ang;
    vec2() = default;
    vec2(T X, T Y) : x(X), y(Y), ang(atan2(y, x)) {}
};

template <typename T>
struct CmpAng
{
    bool operator()(T a, T b)
    {
        return a.ang < b.ang;
    }
};

template <typename T>
using V = vector<T>;

using Point = vec2<dbl>;

void solve(void)
{
    int n, k;
    cin >> n >> k;
    V<Point> ps;
    for (int i = 0; i < n; ++i)
    {
        dbl x, y;
        cin >> x >> y;
        ps.push_back(Point{x, y});
    }
    if (k >= n)
        return cout << "6.2831853072\n", void();
    sort(ps.begin(), ps.end(), CmpAng<Point>());
    ps.resize(2 * n);
    copy_n(ps.begin(), n, ps.begin() + n);
    for (int i = 1; i < 2 * n; ++i)
        while (ps[i].ang < ps[i - 1].ang)
            ps[i].ang += 2 * PI;
    dbl ans = 0;
    for (int l = 0; l < n; ++l)
        ans = max(ans, ps[l + k].ang - ps[l].ang);
    cout << fixed << setprecision(10) << ans << '\n';
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}