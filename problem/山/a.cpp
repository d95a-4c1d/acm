#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;
typedef double db;
const db eps = 1e-5;

struct re
{
    int x, y;
    re operator + (const re &a) const
    {
        return re{x + a.x, y + a.y};
    }
    re operator - (const re &a) const
    {
        return re{x - a.x, y - a.y};
    }
    bool operator < (const re &b) const
    {
        db at = atan2(y, x);
        db bt = atan2(b.y, b.x);
        return at + eps < bt;
    }
    bool operator == (const re &b) const
    {
        return !(*this < b) && !(b < *this);
    }
    bool operator != (const re &b) const
    {
        return !(*this == b);
    }
};

struct seg
{
    re a, b;
    bool operator < (const seg & x) const
    {
        if(b - a != x.b - x.a)
            return b - a < x.b - x.a;
    }
};