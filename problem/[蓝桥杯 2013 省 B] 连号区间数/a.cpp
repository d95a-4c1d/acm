#include <iostream>
#include <array>
#include <algorithm>
#include <ranges>
#include <span>

const size_t N = 50000 + 5;

std::array<int, N> p, mx, mn;
std::array<int, 2 * N> bac;

long long ans;

void calc(int l, int r)
{
    using std::max, std::min;

    if (r - l + 1 < 2)
        return ++ans, void();

    int mid = (l + r) / 2;
    calc(l, mid), calc(mid + 1, r);

    // Init prefix and suffix mx and mn
    mx[mid] = mn[mid] = p[mid];
    for (int i = mid - 1; i >= l; --i)
    {
        mx[i] = max(mx[i + 1], p[i]);
        mn[i] = min(mn[i + 1], p[i]);
    }
    mx[mid + 1] = mn[mid + 1] = p[mid + 1];
    for (int i = mid + 2; i <= r; ++i)
    {
        mx[i] = max(mx[i - 1], p[i]);
        mn[i] = min(mn[i - 1], p[i]);
    }

    // Case 1: both mx and mn at right side.
    for (int j = mid + 1, i = mid; j <= r; ++j)
    {
        for (; i >= l && mx[i] < mx[j] && mn[i] > mn[j]; --i)
            ++bac[N + i];
        ans += bac[N + j - mx[j] + mn[j]];
    }
    for (int j = mid + 1, i = mid; j <= r; ++j)
        for (; i >= l && mx[i] < mx[j] && mn[i] > mn[j]; --i)
            --bac[N + i];

    // Case 2: mx at right side, mn at left side.
    for (int j = mid + 1, i1 = mid, i2 = mid; j <= r; ++j)
    {
        for (; i1 >= l && mx[i1] < mx[j]; ++bac[N + i1 - mn[i1]], --i1);
        for (; i2 > i1 && mn[i2] > mn[j]; --bac[N + i2 - mn[i2]], --i2);
        ans += bac[N + j - mx[j]];
    }
    for (int j = mid + 1, i1 = mid, i2 = mid; j <= r; ++j)
    {
        for (; i1 >= l && mx[i1] < mx[j]; --bac[N + i1 - mn[i1]], --i1);
        for (; i2 > i1 && mn[i2] > mn[j]; ++bac[N + i2 - mn[i2]], --i2);
    }

    // Case 3: both mx and mn at left side.
    for (int i = mid, j = mid + 1; i >= l; --i)
    {
        for (; j <= r && mx[j] < mx[i] && mn[j] > mn[i]; ++j)
            ++bac[j];
        ans += bac[i + mx[i] - mn[i]];
    }
    for (int i = mid, j = mid + 1; i >= l; --i)
        for (; j <= r && mx[j] < mx[i] && mn[j] > mn[i]; ++j)
            --bac[j];

    // Case 4: mx at left side, mn at right side.
    for (int i = mid, j1 = mid + 1, j2 = j1; i >= l; --i)
    {
        for (; j1 <= r && mx[j1] < mx[i]; ++bac[j1 + mn[j1]], ++j1);
        for (; j2 < j1 && mn[j2] > mn[i]; --bac[j2 + mn[j2]], ++j2);
        ans += bac[i + mx[i]];
    }
    for (int i = mid, j1 = mid + 1, j2 = j1; i >= l; --i)
    {
        for (; j1 <= r && mx[j1] < mx[i]; --bac[j1 + mn[j1]], ++j1);
        for (; j2 < j1 && mn[j2] > mn[i]; ++bac[j2 + mn[j2]], ++j2);
    }
}

void calc2(int l, int r)
{
    if (l == r)
        return ++ans, void();

    int mid = (l + r) / 2;
    calc2(l, mid), calc2(mid + 1, r);

    auto L = [&](auto &a) { return std::span(a.data() + l, mid - l + 1) | std::views::reverse; };
    auto R = [&](auto &a) { return std::span(a.data() + mid + 1, r - mid); };

    auto init = [](auto pv, auto mxv, auto mnv) {
        mxv[0] = mnv[0] = pv[0];
        for (int i = 1; i < std::ssize(pv); ++i)
        {
            mxv[i] = std::max(mxv[i - 1], pv[i]);
            mnv[i] = std::min(mnv[i - 1], pv[i]);
        }
    };
    init(L(p), L(mx), L(mn));
    init(R(p), R(mx), R(mn));

    auto solve = [](auto mxL, auto mnL, auto mxR, auto mnR) {
        int lenL = std::ssize(mxL), lenR = std::ssize(mxR);
        int i1 = 0, i2 = 0;
        for (int b = 0; b < lenR; ++b)
        {
            int a = mxR[b] - mnR[b] - b - 1;
            if (a >= 0 && a < lenL && mxL[a] < mxR[b] && mnL[a] > mnR[b])
                ++ans;

            while (i1 < lenL && mxL[i1] < mxR[b]) ++bac[i1 + mnL[i1]], ++i1;
            while (i2 < i1 && mnL[i2] > mnR[b]) --bac[i2 + mnL[i2]], ++i2;
            if (int k = mxR[b] - b - 1; k >= 0)
                ans += bac[k];
        }
        for (int a = i2; a < i1; ++a)
            --bac[a + mnL[a]];
    };

    solve(L(mx), L(mn), R(mx), R(mn));
    solve(R(mx), R(mn), L(mx), L(mn));
}

int main()
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];

    calc2(1, n);
    cout << ans << '\n';
    return 0;
}
