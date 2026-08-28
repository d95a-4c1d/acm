#include <iostream>
#include <climits>
#include <vector>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f;

struct re
{
    int len, maxx, lval, rval;
    bool ok;
};


struct Tree
{
    using T = re;
    static constexpr T unit = re{1, 0, 2, 2, false};
    T f(T a, T b)
    {
        re ans;
        auto &[len, maxx, lval, rval, ok] = ans;
        len = a.len + b.len;
        maxx = max(a.maxx, b.maxx);
        if (!a.ok && !b.ok)
        {
            lval = a.lval > a.len ? a.len + b.lval : a.lval;
            rval = b.rval > b.len ? a.rval + b.len : b.rval;
            maxx = max(maxx, len - lval + 1 - rval + 1);
            ok = false;
        }
        else if (a.ok && b.ok)
        {
            
        }
        else
        {
            ok = true;
        }
        return ans;
    }
    vector<T> s;
    int n;
    Tree(int n = 0, T def = unit) : s(2 * n, def), n(n) {}
    void update(int pos, T val)
    {
        for (s[pos += n] = val; pos /= 2;)
            s[pos] = f(s[pos * 2], s[pos * 2 + 1]);
    }
    T query(int b, int e)
    { // query [b, e)
        T ra = unit, rb = unit;
        for (b += n, e += n; b < e; b /= 2, e /= 2)
        {
            if (b % 2)
                ra = f(ra, s[b++]);
            if (e % 2)
                rb = f(s[--e], rb);
        }
        return f(ra, rb);
    }
};