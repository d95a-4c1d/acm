#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for (int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
typedef long long ll;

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

const int MAXN = 1e6;

struct vec3
{
    int t, x, y, k, c, id;
    char mark;
    bool operator<(const vec3 &a) const
    {
        if (t != a.t) return t < a.t;
        if (x != a.x) return x < a.x;
        return y < a.y;
    }
} a[MAXN], *top = a;
auto cmpx = [](const vec3 &a, const vec3 &b) { return a.x < b.x; };

int ans[MAXN];

void cdq2(vec3 *begin, vec3 *end)
{
    static vec3 tmp[MAXN];
    int tb[MAXN];
    if (begin + 1 == end) return;
    vec3 *mid = begin + (end - begin) / 2;
    cdq2(begin, mid), cdq2(mid, end);
    vec3 *l = begin, *r = mid, *p = tmp;
    while (r < end)
    {
        while (l < mid && l->y <= r->y)
        {
            if (l->mark == 'L') ++tb[l->c];
            *p++ = *l++;
        }
        if (r->mark == 'R') ans[r->id] += tb[r->c];
        *p++ = *r++;
    }
    while (l < mid) *p++ = *l++;
    copy(tmp, p, begin);
}

void cdq(vec3 *begin, vec3 *end)
{
    if (begin + 1 == end) return;
    vec3 *mid = begin + (end - begin) / 2;
    int edge = mid->t;
    cdq(begin, mid), cdq(mid, end);
    for (vec3 *p = begin; p < end; ++p)
        p->mark = p->t < edge ? 'L' : 'R';
    stable_sort(begin, end, cmpx);
    cdq2(begin, end);
}

int n, m;

int time, quecnt;
void query(int x1, int y1, int x2, int y2, int c)
{
    ++quecnt;
    *top++ = vec3{++time, x2, y2, c, 4 * quecnt - 3};
    *top++ = vec3{++time, x1 - 1, y2, c, 4 * quecnt - 2};
    *top++ = vec3{++time, x2, y1 - 1, c, 4 * quecnt - 1};
    *top++ = vec3{++time, x1 - 1, y1 - 1, c, 4 * quecnt};
}

void mdfy(int x, int y, int c)
{
    *top++ = vec3{++time, x, y, c, 0};
}

void answer(void)
{
    rep(i, 1, quecnt)
    {
        long long res = 0;
        res += ans[4 * i - 3];
        res -= ans[4 * i - 2];
        res -= ans[4 * i - 1];
        res += ans[4 * i];
        printf("%lld\n", res);
    }
}

int main(void)
{
    scanf("X %d %d", &n, &m);
    char op[10];
    while (scanf("%s", op) != EOF)
    {
        int a, b, c, d, k;
        if (op[0] == 'L')
            scanf("%d%d%d%d%d", &a, &b, &c, &d, &k), mdfy(a, b, c, d, k);
        else
            scanf("%d%d%d%d", &a, &b, &c, &d), query(a, b, c, d);
    }
    return cdq(a, top), answer(), 0;
}