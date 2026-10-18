#include <iostream>
#include <tuple>
#include <queue>
#include <vector>
#include <map>
#include <unordered_map>
using namespace std;
template <typename T1, typename T2>
using P = pair<T1, T2>;
template <typename T>
using V = vector<T>;

const int LIM = 1e8 + 5;
const int INF = 0x3f3f3f3f;

bool vis[LIM];
int pri[LIM], cnt;
void euler(int c)
{
    for (int i = 2; i <= c; ++i)
    {
        if (!vis[i])
            pri[cnt++] = i;
        for (int j = 0; j < cnt; ++j)
        {
            int p = pri[j];
            if (i * p > c)
                break;
            vis[i * p] = true;
            if (i % p == 0)
                break;
        }
    }
};

int best;

void dfs(int pre, int a, int b, int c)
{
    if (pre > best)
        return;
    if (a + b + c == 0)
    {
        best = min(best, pre);
        return;
    }
    for (int j = 0; j < cnt; ++j)
    {
        int p = pri[j];
        int cur = a % p + b % p + c % p;
        dfs(pre + cur, a / p, b / p, c / p);
        if (p > max(max(a, b), c))
            break;
    }
}

struct Vert
{
    int a, b, c;
};

struct VertCmp
{
    bool operator()(const std::pair<int, Vert> &a,
                    const std::pair<int, Vert> &b) const
    {
        return a.first > b.first;
    }
};

struct VertEqual
{
    bool operator()(const Vert &lhs, const Vert &rhs) const noexcept
    {
        return lhs.a == rhs.a && lhs.b == rhs.b && lhs.c == rhs.c;
    }
};

struct VertHash
{
    size_t operator()(const Vert &u) const noexcept
    {
        using ull = unsigned long long;
        using uint = unsigned int;
        ull h = ((ull)(uint)u.a << 27) | (uint)u.b;
        h = h * 0x9E3779B97F4A7C15ULL + (uint)u.c;
        h ^= h >> 32;
        return (size_t)h;
    }
};

void dijkstra(int a, int b, int c)
{
    using PQueue = priority_queue<P<int, Vert>, V<P<int, Vert>>, VertCmp>;

    PQueue pq;
    unordered_map<Vert, int, VertHash, VertEqual> dis;
    unordered_map<Vert, bool, VertHash, VertEqual> vis;

    Vert s = {a, b, c};
    pq.push({0, s});
    dis[s] = 0;
    while (pq.top().first <= best && !pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        auto [a, b, c] = u;
        if (a + b + c == 0)
        {
            best = min(best, d);
            continue;
        }
        auto it = vis.find(u);
        if (it != vis.end())
            continue;
        vis[u] = true;
        d = dis[u];
        for (int j = 0; j < cnt; ++j)
        {
            int p = pri[j];
            int w = a % p + b % p + c % p;
            Vert v = {a / p, b / p, c / p};

            auto it = dis.find(v);
            if (it == dis.end() || dis[u] + w < it->second)
            {
                dis[v] = d + w;
                pq.push({d + w, v});
            }
            if (p > max(max(a, b), c))
                break;
        }
    }
}

int main(void)
{
    int a, b, c;
    cin >> a >> b >> c;
    euler(c);
    best = INF;
    // dfs(0, a, b, c);
    dijkstra(a, b, c);
    cout << best << '\n';
}