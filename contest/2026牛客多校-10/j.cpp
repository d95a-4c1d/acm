#include <algorithm>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>
using namespace std;

struct Vert;

struct Edge
{
    Vert *u;
    Vert *v;
    Edge *next;
    int id;
};

struct Vert
{
    int dfn = 0;
    Edge *head = nullptr;
};

struct Graph
{
    vector<Vert> verts;
    vector<Edge> edges;

    Graph(int n, const vector<pair<int, int>> &record) : verts(n)
    {
        edges.reserve(record.size() * 2);
        for (int id = 0; id < static_cast<int>(record.size()); ++id)
        {
            auto [uid, vid] = record[id];
            Vert *u = &verts[uid], *v = &verts[vid];
            u->head = &edges.emplace_back(Edge{u, v, u->head, id});
            v->head = &edges.emplace_back(Edge{v, u, v->head, id});
        }
    }
};

struct Tarjan
{
    Graph &graph;
    int timer = 0;
    stack<Edge *> path;
    vector<int> cnt;
    vector<int> answer;

    explicit Tarjan(Graph &g)
        : graph(g), cnt(g.verts.size()), answer(g.verts.size()) {}

    int index(Vert *v) const
    {
        return static_cast<int>(v - graph.verts.data());
    }

    void add_vert(Vert *v, vector<Vert *> &touched)
    {
        int id = index(v);
        if (cnt[id]++ == 0)
            touched.push_back(v);
    }

    void finish_component(Edge *bottom)
    {
        vector<Vert *> touched;
        while (true)
        {
            Edge *e = path.top();
            path.pop();
            add_vert(e->u, touched);
            add_vert(e->v, touched);
            if (e == bottom)
                break;
        }

        for (Vert *v : touched)
        {
            int id = index(v);
            answer[id] += cnt[id] / 2;
            cnt[id] = 0;
        }
    }

    int dfs(Vert *u, int parent_edge)
    {
        int low = u->dfn = ++timer;
        for (Edge *e = u->head; e; e = e->next)
        {
            if (e->id == parent_edge)
                continue;

            Vert *v = e->v;
            if (!v->dfn)
            {
                path.push(e);
                int low_v = dfs(v, e->id);
                low = min(low, low_v);
                if (low_v >= u->dfn)
                    finish_component(e);
            }
            else if (v->dfn < u->dfn)
            {
                path.push(e);
                low = min(low, v->dfn);
            }
        }
        return low;
    }

    const vector<int> &solve()
    {
        for (int i = 1; i < static_cast<int>(graph.verts.size()); ++i)
            if (!graph.verts[i].dfn)
                dfs(&graph.verts[i], -1);
        return answer;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int test_count;
    cin >> test_count;
    while (test_count--)
    {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> record;
        record.reserve(m);
        for (int i = 0; i < m; ++i)
        {
            int u, v;
            cin >> u >> v;
            record.emplace_back(u, v);
        }

        Graph graph(n + 1, record);
        Tarjan tarjan(graph);
        const vector<int> &answer = tarjan.solve();
        for (int i = 1; i <= n; ++i)
        {
            if (i > 1)
                cout << ' ';
            cout << answer[i];
        }
        cout << '\n';
    }
}
