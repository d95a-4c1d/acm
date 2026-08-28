#include <cstdio>
#include <cctype>
#include <algorithm>
using namespace std;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    template <typename T>
    void rd(T &x)
    {
        x = 0;
        int ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
    }
} using FR::rd;

const int MAXN = 1e5 + 5;

int a[MAXN], b[MAXN], c[MAXN];
char buf[MAXN];

int main(void)
{
    int n;
    scanf("%d%s", &n, buf + 1);
    for (int i = 1; i <= n; ++i) a[i] = buf[i] - '0';
    scanf("%s", buf + 1);
    for (int i = 1; i <= n; ++i) b[i] = buf[i] - '0';
    fill(c + 1, c + n + 1, 1);
    for (int k = 1; k <= n; ++k) {
        int cnt0 = 0, cnt1 = 0;
        for (int i = 1; i <= k; ++i) {
            cnt0 += a[i] ^ 1;
            cnt1 += a[i];
        }
        for (int i = k; i <= n; ++i) {
            if(b[i] ^ (cnt1 > cnt0)) {
                c[k] = 0;
                break;
            }
            cnt0 -= a[i-k+1] ^ 1;
            cnt1 -= a[i-k+1];
            cnt0 += a[i+1] ^ 1;
            cnt1 += a[i+1];
        }
    }
    for (int k = 1; k <= n; ++k) printf("%d", c[k]);
    printf("\n");
    return 0;
}