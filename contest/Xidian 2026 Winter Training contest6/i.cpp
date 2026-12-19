#include <iostream>
#include <vector>
#include <stack>
using namespace std;

const long long P = 1000696967;

struct modint
{
    long long x;

    modint() = default;
    modint(long long x) : x(x % P) {}

    #define IMPL(OP) const modint operator OP (const modint &rhs) const\
    {\
        return (x OP rhs.x) % P;\
    }

    #define IMPLEQ(OP) const modint operator OP##= (const modint &rhs)\
    {\
        return x = (x OP rhs.x) % P;\
    }

    IMPL(+)
    IMPL(-)
    IMPL(*)
    IMPLEQ(+)
    IMPLEQ(-)
    IMPLEQ(*)
};

struct re
{
    int num, pos, cnt;
};

modint qpow(modint x, long long k)
{
    modint ans = 1;
    while (k)
    {
        if (k & 1)
            ans *= x;
        x *= x, k >>= 1;
    }
    return ans;
}

const modint INV = qpow(10, P - 2);

int main(void)
{
    string s;
    cin >> s;
    int n = s.size();
    for (int i = 0; i < n; ++i)
        s[i] -= '0';
    vector<modint> lf(n), rf(n);
    
    // ->
    stack<re> stk;
    modint sum[10] = {0};