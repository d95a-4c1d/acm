#include <cstdio>
typedef __int128_t ll;

ll gcd(ll a, ll b)
{return b == 0 ? a : gcd(b, a % b);}

struct real
{
    ll a, b;
    real operator - (void) const
    {
        return real{-a, b};
    }
    real operator - (const real &x) const
    {
        return *this + (-x);
    }
    real operator + (const real &x) const
    {
        real res = {a * x.b + x.a * b, b * x.b};
        ll g = gcd(res.a, res.b);
        res.a /= g, res.b /= g;
        return res;
    }
    real operator * (const real &x) const
    {
        real res = {a * x.a, b * x.b};
        ll g = gcd(res.a, res.b);
        res.a /= g, res.b /= g;
        return res;
    }
    real operator / (const real &x) const
    {
        real res = {a * x.b, b * x.a};
        ll g = gcd(res.a, res.b);
        res.a /= g, res.b /= g;
        return res;
    }
};

int main(void)
{
    ;
}