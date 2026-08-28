#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <functional>
using namespace std;

const int INF = 0x3f3f3f3f;

template<typename T>
using small_queue = priority_queue<T, vector<T>, greater<T>>;

struct re
{
    int cost, need;

    friend bool operator < (const re &lhs, const re &rhs)
    {
        if (lhs.cost != rhs.cost)
            return lhs.cost < rhs.cost;
        return lhs.need < rhs.need;
    }

    struct Factory
    {
        int V;
        re make(re o, int w)
        {
            re res{o.cost, o.need + w};
            if (res.need > V)
                ++res.cost, res.need = w;
            return res;
        }
    };
};

struct Vert { Edge *head{nullptr}; re d{INF, INF}; };
struct Edge { Vert *v; int w; Edge *next; };

struct Graph
{
    vector<Vert> verts;
    vector<Edge> edges;

    void add(int uid, int vid, int w)
    {
        Vert *u = &verts[uid], *v = &verts[vid];
        u->head = &edges.emplace_back(Edge{v, w, u->head});
        v->head = &edges.emplace_back(Edge{u, w, v->head});
    }
};

struct Dijkstra : Graph
{
    Dijkstra(const Graph &g) : g(g) {}

    vector<re> run(int V, int Tid)
    {
        Vert *T = &verts[Tid];
        T->d = re{1, 0};
        small_queue<pair<re, Vert *>> q;
        re::Factory rf(V);
        q.emplace(T->d, T);
        while (!q.empty())
        {
            Vert *u = q.top().second;
            q.pop();
            for (Edge *e = u->head; e; e = e->next)
            {
                re cur = rf.make(, w);
                if (cur < v->d)
                    d[v] = cur, q.emplace(d[v], v);
            }
        }

        return d;
    }
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n, m, V, T;
    cin >> n >> m >> V >> T;
    Graph g(n);
    for (int i = 1, u, v, w; i <= m; ++i)
        cin >> u >> v >> w, g.link(u, v, w);
    Dijkstra dij(g);
    auto res = dij.run(V, T);
    for (int i = 1; i <= n; ++i)
        cout << (res[i].cost == INF ? -1 : res[i].cost) << ' ';
}