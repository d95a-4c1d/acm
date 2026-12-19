#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

struct Vert;

struct Edge
{
    Vert *v;
    Edge *next;
};

struct Vert
{
    Edge *head = nullptr;
    int dfn = 0;
};

struct Graph
{
    vector<Vert> verts;
    vector<Edge> edges;
    vector<pair<int, int>> record;
    void build(void)
    {
        edges.reserve(record.size());
        for (auto [uid, vid] : record)
        {
            Vert *u = &verts[uid], *v = &verts[vid];
            u->head = &edges.emplace_back(Edge{v, u->head});
        }
    }
    Graph(int size) : verts(size) {}
    Graph(int size, vector<pair<int, int>> rec)
        : verts(size), record(rec) { build(); }
};

struct Tarjan
{
    int dfn;
    stack<Vert *> path;
    vector<vector<Vert *>> scc;

    int dfs(Vert *u, Vert *p)
    {
        int low = u->dfn = ++dfn;
        path.push(u);
        for (Edge *e = u->head; e; e = e->next)
        {
            if (e->v == p)
                continue;
            if (e->v->dfn)
            {
                low = min(low, e->v->dfn);
                continue;
            }

            int lowv = dfs(e->v, u);
            low = min(low, lowv);
            if (lowv >= u->dfn)
            {
                auto &it = scc.emplace_back();
                while (it.empty() || it.back() != e->v)
                    it.push_back(path.top()), path.pop();
                it.push_back(u);
            }
        }
        if (!u->head)
            scc.push_back({u});
        return low;
    }
};

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    vector<pair<int, int>> rec;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        if (u == v)
            continue;
        rec.emplace_back(u, v);
        rec.emplace_back(v, u);
    }
    Graph g(n + 1, rec);
    Tarjan t;

    for (int i = 1; i <= n; ++i)
    {
        Vert *v = &g.verts[i];
        if (!v->dfn)
            t.dfs(v, nullptr);
    }

    printf("%d\n", (int)t.scc.size());
    for (auto &it : t.scc)
    {
        printf("%d ", (int)it.size());
        for (Vert *v : it) printf("%d ", (int)(v - g.verts.data()));
        printf("\n");
    }
}