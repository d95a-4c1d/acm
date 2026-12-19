#include <cstdio>
#include <cctype>
#include <cstring>
#include <functional>
#include <algorithm>
const int MAXN = 5e5 + 114;
typedef unsigned long long ull;
using namespace std;
int a[MAXN], n;
long long ans;

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0, sig = 1;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x * sig;
    }
} using FR::rd;

void cdq(int *begin, int *end)
{
    if(begin + 1 == end) return;
    int *mid = begin + (end - begin) / 2;
    cdq(begin, mid), cdq(mid, end);
    int sum = mid - begin;
    std::inplace_merge(begin, mid, end, [&sum](int a, int b) {
            return a < b ? (ans += sum, true) : (--sum, false);
    });
}

struct vec1
{
    int val;
    char mark;
    bool operator < (const vec1 & a) const { return val < a.val; }
} b[MAXN];

void skd(vec1 *begin, vec1 *end) {
    if (end - begin <= 1) return;
    vec1 *pivot = begin + (end - begin) / 2;
    for(vec1 *p = begin; p != pivot; ++p) p->mark = 'L';
    for(vec1 *p = pivot; p != end; ++p) p->mark = 'R';
    vec1 *mid = stable_partition(begin, end, [pivot](auto a){return a < *pivot;});
    int cntl = 0, cntr = 0;
    for(vec1 *p = begin; p != mid; ++p) cntl += p->mark == 'R';
    for(vec1 *p = mid; p != end; ++p) cntr += p->mark == 'L';
    ans += 1ll * cntl * cntr;
    skd(begin, mid), skd(mid + 1, end);
}

int main(void)
{
    n = rd();
    for (int i = 1; i <= n; i++) b[i].val = rd();
    skd(b + 1, b + n + 1);
    printf("%lld\n", ans);
    return 0;
}