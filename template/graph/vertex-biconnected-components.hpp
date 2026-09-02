#pragma once
#include <algorithm>
#include <stack>
#include <utility>
#include <vector>
using namespace std;

namespace vertex_bcc
{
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

    Graph(size_t size, const vector<pair<int, int>> &record)
        : verts(size)
    {
        edges.reserve(record.size() * 2);
        for (auto [uid, vid] : record)
        {
            Vert *u = &verts[uid], *v = &verts[vid];
            u->head = &edges.emplace_back(Edge{v, u->head});
            v->head = &edges.emplace_back(Edge{u, v->head});
        }
    }

    Graph(const Graph &) = delete;
    Graph &operator=(const Graph &) = delete;
    Graph(Graph &&) = delete;
    Graph &operator=(Graph &&) = delete;
};

struct Tarjan
{
    int dfn = 0;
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
                auto &component = scc.emplace_back();
                while (component.empty() || component.back() != e->v)
                {
                    component.push_back(path.top());
                    path.pop();
                }
                component.push_back(u);
            }
        }
        if (!u->head)
            scc.push_back({u});
        return low;
    }

    const vector<vector<Vert *>> &find_components(Graph &graph)
    {
        dfn = 0;
        path = {};
        scc.clear();
        for (Vert &v : graph.verts)
            v.dfn = 0;

        for (Vert &v : graph.verts)
            if (!v.dfn)
            {
                dfs(&v, nullptr);
                path.pop();
            }
        return scc;
    }
};
} // namespace vertex_bcc
