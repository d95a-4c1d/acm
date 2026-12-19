#include <cmath>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct vec3
{
    int d, p, l; // 美味度 价格/升 用量限制
    bool operator < (const vec3 &a) const {return d > a.d;}
};

int main(void)
{
    freopen("juice.in", "r", stdin);
    freopen("juice.out", "w", stdout);
    int n, m;
    scanf("%d%d", &n, &m);
    vector<vec3> a(n);
    for(vec3 &i : a) scanf("%d%d%d", &i.d, &i.p, &i.l);
    sort(a.begin(), a.end());
    vector<int> s(n);
    s[0] = a[0].l;
    for(int i = 1; i < n; ++i)
        s[i] = s[i-1] + a[i].l;
    while(m--)
    {
        int g, l;
        scanf("%d%d", &g, &l);
        if(g < l)
        {
            printf("-1\n");
            continue;
        }
        int p = distance(s.begin(), lower_bound(s.begin(), s.end(), l));
        printf("%d\n", a[p].d);
    }
    return 0;
}