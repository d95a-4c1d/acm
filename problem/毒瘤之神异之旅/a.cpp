#include <cstdio>
#include <cctype>

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    template<typename T>
    void rd(T &x)
    {
        x = 0;
        int ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = (T)10 * x + ch - '0', ch = gc();
    }
} using FR::rd;

const int MAXN = 1e4 + 5;
const int P = 1e9 + 7;

int qpow(int x, int k)
{
    int tmp = x, res = 1;
    while(k)
    {
        if(k & 1) res = 1ll * res * tmp % P;
        tmp = 1ll * tmp * tmp % P, k >>= 1;
    }
    return res;
}

int f[MAXN];

int main(void)
{
    int n, k, m;
    rd(n), rd(k), rd(m);
    for(int i = 1; i <= k; ++i)
    {
    }
}