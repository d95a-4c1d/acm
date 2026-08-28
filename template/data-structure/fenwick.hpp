#pragma once
#include <vector>
using namespace std;

template <class T>
struct Fenwick
{
    int n;
    vector<T> t;

    explicit Fenwick(int size) : n(size), t(size + 1) {}

    void add(int p, T x)
    {
        for (; p <= n; p += p & -p)
            t[p] += x;
    }

    T sum(int p) const
    {
        T ans{};
        for (; p > 0; p -= p & -p)
            ans += t[p];
        return ans;
    }

    T sum(int l, int r) const
    {
        return sum(r) - sum(l - 1);
    }

    int lower_bound(T x) const
    {
        int p = 0;
        T pref{};
        int step = 1;
        while ((step << 1) <= n)
            step <<= 1;
        for (; step; step >>= 1)
            if (p + step <= n && pref + t[p + step] < x)
                pref += t[p += step];
        return p + 1;
    }
};
