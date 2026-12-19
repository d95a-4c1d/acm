#include <iostream>
#include <vector>
#include <queue>
#include <list>
#include <tuple>
#include <utility>
#include <functional>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

struct edge{int to, dis;};

struct graph
{
    int n;
    vector<vector<edge>> e;
    void add(int u, int v, int w)
    {
        e[u].push_back(edge{v, w});
    }
    graph(int _n) : n(_n), e(_n + 1) {}
};

vector<int> BFS(const graph &_g, const vector<int> &source)
{
    vector<int> dis(_g.n + 1);
    vector<bool> vis(_g.n + 1);
    queue<tuple<int, int>> q;
    for(const int &i : source)
        q.push(make_tuple(i, 0));
    while(!q.empty())
    {
        int u, d;
        tie(u, d) = q.front(), q.pop();
        if(vis[u]) continue;
        vis[u] = true, dis[u] = d;
        for(const edge &i : _g.e[u])
            q.push(make_tuple(i.to, d + 1));
    }
    return dis;
}

struct mfset
{
    vector<int> fa;
    mfset(int n) : fa(n + 1)
    {
        for(int i = 0; i <= n; ++i) fa[i] = i;
    }
    int find(int x)
    {
        return fa[x] == x ? x : (fa[x] = find(fa[x]));
    }
    void merge(int x, int y)
    {
        int fx = find(x), fy = find(y);
        if(fx != fy) fa[fx] = fy;
    }
};

int sol(const graph &g, vector<int> dis, int s, int t)
{
    vector<pair<int, int>> points(g.n + 1);
    vector<bool> available(g.n + 1);
    for(int i = 1; i <= g.n; ++i)
        points[i] = make_pair(dis[i], i);
    sort(points.begin(), points.end(), greater<>());
    mfset st(g.n);
    int ans = INF;
    for(const auto &u : points)
    {
        available[u.second] = true;
        for(const auto &i : g.e[u.second]) if(available[i.to])
        {
            st.merge(u.second, i.to);
            ans = min(ans, u.first);
            if(st.find(s) == st.find(t)) return ans;
        }
    }
    return ans;
}

int n, m;

struct vec2
{
    int i, j, id;
    vec2(void) : i(0), j(0), id(0) {}
    vec2(int _i, int _j) : i(_i), j(_j), id((_i - 1) * m + _j) {}
};

enum type {air, from, to, enemy};

bool check(vec2 pos)
{
    return pos.i >= 1 && pos.i <= n && pos.j >= 1 && pos.j <= m;
}

tuple<graph, vector<int>, int, int> gen(const vector<vector<type>> &mp)
{
    graph g(n * m);
    vector<int> ene;
    int s = 0, t = 0;
    for(int i = 1; i <= n; ++i)
        for(int j = 1; j <= m; ++j)
        {
            if(mp[i][j] == enemy) ene.push_back(vec2(i, j).id);
            else if(mp[i][j] == from) s = vec2(i, j).id;
            else if(mp[i][j] == to) t = vec2(i, j).id;
            if(check(vec2(i + 1, j))) g.add(vec2(i, j).id, vec2(i + 1, j).id, 1);
            if(check(vec2(i, j + 1))) g.add(vec2(i, j).id, vec2(i, j + 1).id, 1);
            if(check(vec2(i - 1, j))) g.add(vec2(i, j).id, vec2(i - 1, j).id, 1);
            if(check(vec2(i, j - 1))) g.add(vec2(i, j).id, vec2(i, j - 1).id, 1);
        }
    return make_tuple(g, ene, s, t);
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    cin >> n >> m;
    vector<vector<type>> mp(n + 1, vector<type>(m + 1));
    string buf;
    for(int i = 1; i <= n; ++i)
    {
        cin >> buf;
        for(int j = 0; j < m; ++j)
        {
            if(buf[j] == '.') mp[i][j + 1] = air;
            if(buf[j] == 'V') mp[i][j + 1] = from;
            if(buf[j] == 'J') mp[i][j + 1] = to;
            if(buf[j] == '+') mp[i][j + 1] = enemy;
        }
    }
    graph g(n * m);
    vector<int> enemies;
    int s, t;
    tie(g, enemies, s, t) = gen(mp); // 原图
    vector<int> dis = BFS(g, enemies); // 得到最近敌人的距离
    int ans = sol(g, dis, s, t);
    return printf("%d", ans), 0;
    // graph g3 = mst(g2); // “最大生成树”
    // int ans = find_path(g3, from << 1, (to << 1) | 1).ans;
    // return cout << ans, 0;
}