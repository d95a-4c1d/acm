#include <cstdio>
#include <cctype>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 105;
int a[MAXN];

int main(void)
{
    int n = rd(), ava = 0, cnt = 0;
    rep(i, 1, n) a[i] = rd(), ava += a[i];
    ava /= n;
    rep(i, 1, n - 1) if(a[i] != ava) ++cnt, a[i+1] -= ava - a[i];
    return printf("%d\n", cnt), 0;
}

