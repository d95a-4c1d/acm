#pragma once
#include <iostream>
using namespace std;

template <int MOD>
struct ModInt
{
    int val;

    ModInt(long long x = 0) : val((x % MOD + MOD) % MOD) {}

    ModInt &operator+=(const ModInt &rhs)
    {
        if ((val += rhs.val) >= MOD)
            val -= MOD;
        return *this;
    }

    ModInt &operator-=(const ModInt &rhs)
    {
        if ((val -= rhs.val) < 0)
            val += MOD;
        return *this;
    }

    ModInt &operator*=(const ModInt &rhs)
    {
        val = (long long)val * rhs.val % MOD;
        return *this;
    }

    friend ModInt operator+(ModInt lhs, const ModInt &rhs) { return lhs += rhs; }
    friend ModInt operator-(ModInt lhs, const ModInt &rhs) { return lhs -= rhs; }
    friend ModInt operator*(ModInt lhs, const ModInt &rhs) { return lhs *= rhs; }

    ModInt pow(long long n) const
    {
        ModInt x = *this, ans = 1;
        for (; n; n >>= 1, x *= x)
            if (n & 1)
                ans *= x;
        return ans;
    }

    ModInt inv() const { return pow(MOD - 2); }
    ModInt &operator/=(const ModInt &rhs) { return *this *= rhs.inv(); }
    friend ModInt operator/(ModInt lhs, const ModInt &rhs) { return lhs /= rhs; }
    friend ostream &operator<<(ostream &out, const ModInt &x) { return out << x.val; }
};
