#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <queue>
using namespace std;
typedef long long ll;

const int MAXN = 2500 + 5;
const int MAXM = 2 * 1e4 + 5;

struct Path
{
    int v1, v2; // 1 to v1 to v2.
    ll val;
    bool operator < (const Path &x) const {return val > x.val;}
    bool operator == (const Path &x) const 
    {
        int v[4] = {v1, v2, x.v1, x.v2};
        return sort(v, v+4), unique(v, v+4) - v < 4;
    }
};

int n, m, k; // Inputs.
ll d[MAXN];
int head[MAXN], to[MAXM], nxt[MAXM];
void add(int u, int v)
{
    static int cnt;
    nxt[++cnt] = head[u];
    head[u] = cnt;
    to[cnt] = v;
}

bool reach[MAXN][MAXN];
vector<Path> v[MAXN];

void getreach(void)
{
    queue<pair<int, int>> q;
    for(int s = 1; s <= n; ++s)
    {
        q.push({s, -1});
        while(!q.empty())
        {
            int u = q.front().first, t = q.front().second;
            q.pop();
            if(reach[s][u] || t > k) continue;
            reach[s][u] = true;
            for(int i = head[u]; i; i = nxt[i])
                q.push({to[i], t + 1});
        }
    }
}

void getpath(void)
{
    for(int i = 2; i <= n; ++i) // Path ends at i.
        for(int j = 2; j <= n; ++j)
         {
            if(i == j || !reach[1][j] || !reach[j][i]) continue;
            v[i].push_back({j, i, d[j] + d[i]});
            std::sort(v[i].begin(), v[i].end());
            if(v[i].size() > 3) v[i].pop_back();
         }
}
ll getans(void)
{
    ll res = 0;
    for(int i = 2; i <= n; ++i) // Path ends at i.
        for(int j = 2; j <= n; ++j)
         {
            if(i == j || !reach[i][j]) continue;
            auto p1 = v[i].begin(), p2 = v[j].begin();
            while(p1 != v[i].end() && p2 != v[j].end() && *p1 == *p2)
            {
                if(p1 + 1 == v[i].end()) ++p2;
                else if(p2 + 1 == v[j].end()) ++p1;
                else if(p2->val + (p1 + 1)->val > (p2 + 1)->val + p1->val) ++p1;
                else if(p2->val + (p1 + 1)->val < (p2 + 1)->val + p1->val) ++p2;
                else if(*p1 == *(p2 + 1) || *(p1 + 1) == *p2) break;
                else ++p1, ++p2;
            }
            if(p1 != v[i].end() && p2 != v[j].end()) res = max(res, p1->val + p2->val);
         }
    return res;
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);

    cin >> n >> m >> k;
    for(int i = 2; i <= n; ++i) cin >> d[i];
    for(int i = 1, u, v; i <= m; ++i)
        cin >> u >> v, add(u, v), add(v, u);
    return cout << (getreach(), getpath(), getans()), 0;
}