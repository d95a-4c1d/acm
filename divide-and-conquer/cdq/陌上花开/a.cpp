#include <cstdio>
#include <cctype>
#include <cstring>
#include <algorithm>
using namespace std;

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 1e5 + 5;

struct vec3
{
    int x, y, z, w, ans;
    char mark;
    bool operator < (const vec3 &b) const
    {
        if(x != b.x) return x < b.x;
        if(y != b.y) return y < b.y;
        return z < b.z;
    }
    bool operator == (const vec3 &b) const
    {
        return !(*this < b) && !(b < *this);
    }
} a[MAXN], b[MAXN], tmp[MAXN];
int sum[MAXN];

auto cmpx = [](const vec3 &a, const vec3&b) { return a.x < b.x;};
auto cmpy = [](const vec3 &a, const vec3&b) { return a.y < b.y;};

void cdq2(vec3 *begin, vec3 *end)
{
    if(begin + 1 == end) return;
    vec3 *mid = begin + (end - begin) / 2;
    cdq2(begin, mid), cdq2(mid, end);
    const vec3 *l = begin;
    vec3 *r = mid, *p = tmp;
    int cnt = 0;
    while(r < end)
    {
        while(l < mid && l->z <= r->z)
            cnt += l->w * (l->mark == 'L'), *p++ = *l++;
        r->ans += (r->mark == 'R') * cnt, *p++ = *r++;
    }
    while(l < mid) *p++ = *l++;
    copy(tmp, p, begin);
}

void cdq(vec3 *begin, vec3 *end)
{
    static vec3 tmp[MAXN];
    if (begin + 1 == end) return;
    vec3 *mid = begin + ((end - begin) >> 1);
    vec3 edge = *mid;
    cdq(begin, mid), cdq(mid, end);
    for (vec3 *p = begin; p < end; ++p)
        p->mark = !(*p < edge) * ('R' - 'L') + 'L';
    merge(begin, mid, mid, end, tmp, cmpy);
    memcpy(begin, tmp, sizeof(vec3) * (end - begin));
    cdq2(begin, end);
    memcpy(begin, tmp, sizeof(vec3) * (end - begin));
}

int main(void)
{
    int n = rd(), k = rd();
    vec3 *tot = b;
    while(tot < b + n)
    {
        int x = rd(), y = rd(), z = rd();
        *tot++ = {x, y, z, 1, 0, '\0'};
    }
    sort(b, tot);
    tot = a;
    *tot = *b;
    vec3 *p = b + 1;
    while(p < b + n)
    {
        if(*p == *tot) ++tot->w;
        else *++tot = *p;
        ++p;
    }
    cdq(a, tot + 1);
    for(vec3 *i = a; i <= tot; ++i) sum[i->ans + i->w - 1] += i->w;//, printf("%d ", i->z);
    // printf("\n");
    for(int *i = sum; i < sum + n; ++i) printf("%d\n", *i);
    return 0;
}