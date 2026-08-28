#include <iostream>
#include <vector>
#include <tuple>
#include <queue>
#include <deque>

using namespace std;
using tiii = tuple<int, int, int>;

#define eb emplace_back
#define for_each_edge(u) for (E *e = u->head; e; e = e->nxt)

const int INF = 0x7fffffff;

struct E;

struct V
{
    E *head, *curr;
    int dep;
};

struct E
{
    V *v;
    int cap;
    E *nxt;
};

struct Graph
{
    vector<V> vs;
    vector<E> es;
    vector<tuple<int, int, int>> rec;

    int idx(E *e) { return e - es.data(); }
    E *ptr(int id) { return es.data() + id; }
    E *rev(E *e) { return ptr(idx(e) ^ 1); }
    void build(int n)
    {
        vs.assign(n, V{nullptr, nullptr, 0});
        es.reserve(rec.size() * 2);
        for (auto [u, v, cap] : rec)
        {
            vs[u].head = &es.emplace_back(E{&vs[v], cap, vs[u].head});
            vs[v].head = &es.emplace_back(E{&vs[u], 0, vs[v].head});
        }
    }
};

struct Dinic : Graph
{
    long long maxFlow;
    V *src, *trg;

    bool bfs(void)
    {
        for (V &o : vs)
            o.dep = 0;
        queue<V *> q;

        src->dep = 1;
        q.push(src);
        while (!q.empty())
        {
            V *u = q.front();
            q.pop();
            for_each_edge(u)
            {
                V *v = e->v;
                if (!v->dep && e->cap > 0)
                    v->dep = u->dep + 1, q.push(v);
            }
        }
        return trg->dep;
    }

    int dfs(V *u, int flow)
    {
        if (u == trg || !flow)
            return flow;

        int res = 0;
        for (E *&e = u->curr; e; e = e->nxt)
        {
            V *v = e->v;
            if (v->dep == u->dep + 1)
            {
                int d = dfs(v, min(flow - res, e->cap));
                res += d, e->cap -= d, rev(e)->cap += d;
                if (res == flow)
                    return res;
            }
        }
        return res;
    }

    void run(int s, int t)
    {
        src = &vs[s], trg = &vs[t];
        maxFlow = 0;
        while (bfs())
        {
            for (V &o : vs)
                o.curr = o.head;
            maxFlow += dfs(src, INF);
        }
    }
};

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    Dinic dinic;
    dinic.rec.reserve(m);
    while (m--)
    {
        int u, v, cap;
        cin >> u >> v >> cap;
        dinic.rec.eb(u, v, cap);
    }

    dinic.build(n + 1);
    dinic.run(s, t);

    cout << dinic.maxFlow << '\n';
    return 0;
}
