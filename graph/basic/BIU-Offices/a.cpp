#include <cstdio>
#include <cctype>
#include <cstring>
#include <set>
#include <vector>
#include <algorithm>
#include <utility>
#include <functional>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define fore(u, v) int v; for(edge *u##i = head[u]; u##i && (v = u##i->to); u##i = u##i->nxt)
using namespace std;

const int MAXM = 4e6 + 5;
const int MAXN = 1e5 + 5;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    inline int rd(void)
    {
        int x = 0, ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;
int n, m, s, id[MAXN];
vector<pair<int, int>> edg;
// void add(int u, int v){*top = {v, head[u]}, head[u] = top++;}

set<int> st;
int dfs(int u)
{
    id[u] = s, st.erase(u);
    int size = 1, v = 0;
    for(auto it = st.begin(); it != st.end() && (v = *it); it = st.lower_bound(v + 1)) if(
        !binary_search(edg.begin(), edg.end(), make_pair(u, v)) &&
        !binary_search(edg.begin(), edg.end(), make_pair(v, u))
    ) size += dfs(v);
    return size;
}

int main(void)
{
    n = rd(), m = rd();
    rep(i, 1, m)
    {
        int u = rd(), v = rd();
        edg.push_back({u, v});
    }
    sort(edg.begin(), edg.end());
    vector<int> res;
    rep(i, 1, n) st.insert(i);
    for(s = 1; s <= n; ++s) if(!id[s]) res.push_back(dfs(s));
    sort(res.begin(), res.end());
    printf("%d\n", (int)res.size());
    for(int i : res) printf("%d ", i);
    return printf("\n"), 0;
}