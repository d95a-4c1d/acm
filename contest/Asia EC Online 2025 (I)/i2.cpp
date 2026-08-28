#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define N 200003

struct Edge {
    int to, w, nxt;
} p[N];

struct State {
    int node;
    ll bag, used;
    bool operator<(const State &a) const {
        if (bag != a.bag) return bag > a.bag; // 小根堆
        return used > a.used;
    }
};

int head[N], cnt;
int n, m, V, T;

void add(int x, int y, int z) {
    p[++cnt].to = y;
    p[cnt].w = z;
    p[cnt].nxt = head[x];
    head[x] = cnt;
}

// 每个点维护若干 (used, bag) 状态，map 按 used 排序
vector<map<int, ll>> best;

void dij(int s) {
    best.assign(n + 1, {});
    priority_queue<State> pq;

    best[s][0] = 0; // 起点 0 背包 0 已用
    pq.push({s, 0, 0});

    while (!pq.empty()) {
        auto cur = pq.top();
        pq.pop();
        int u = cur.node;
        ll bag = cur.bag, used = cur.used;

        // 如果已有更优方案，跳过
        if (best[u].count(used) && best[u][used] < bag) continue;

        for (int i = head[u]; i; i = p[i].nxt) {
            int v = p[i].to, w = p[i].w;
            ll nbag = bag, nused = used + w;
            if (nused > V) {
                nbag = bag + 1;
                nused = w;
            }
            // 剪枝：如果已有一个状态 used' <= nused 且背包数 <= nbag，则丢弃
            auto it = best[v].lower_bound(nused);
            bool dominated = false;
            if (it != best[v].begin()) {
                --it;
                if (it->second <= nbag) dominated = true;
            }
            if (dominated) continue;

            // 插入新状态
            if (!best[v].count(nused) || best[v][nused] > nbag) {
                best[v][nused] = nbag;
                pq.push({v, nbag, nused});
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m >> V >> T;
    for (int i = 1; i <= m; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        add(x, y, z);
        add(y, x, z);
    }

    dij(T);

    for (int i = 1; i <= n; i++) {
        if (best[i].empty()) cout << -1 << " ";
        else {
            ll ans = LLONG_MAX;
            for (auto &kv : best[i]) ans = min(ans, kv.second + 1); // 背包编号从1开始
            cout << ans << " ";
        }
    }
    return 0;
}