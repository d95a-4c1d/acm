#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <unordered_map>
using namespace std;

const int INF = 0x3f3f3f3f;

int n;                              // 左部点数量
int K;                              // 去重后的右部点局部数量
vector<vector<pair<int, int>>> adj; // adj[u] = {右部点局部id, 权重}
vector<int> lx, ly;                 // 顶标
vector<int> matchL, matchR;         // 匹配：matchL[u] = 右部点局部id，matchR[v] = 左部点
vector<int> slack;                  // slack[v]：当前交错树内左部点到右部点 v 的最小顶标差
vector<int> pre;                    // pre[v]：右部点 v 在交错树中的前驱左部点
vector<bool> visx, visy;            // 是否在交错树中

// BFS 增广，根为左部点 u（调用时 u 一定是未匹配的）
bool bfs(int u)
{
    // 每轮增广前重置状态
    fill(visx.begin(), visx.end(), false);
    fill(visy.begin(), visy.end(), false);
    fill(slack.begin(), slack.end(), INF);
    fill(pre.begin(), pre.end(), -1);

    queue<int> q;
    q.push(u);
    visx[u] = true;

    while (true)
    {
        // 扩展交错树
        while (!q.empty())
        {
            int x = q.front();
            q.pop();
            for (auto &[v, w] : adj[x])
            {
                if (visy[v])
                    continue;
                int gap = lx[x] + ly[v] - w;
                if (gap < slack[v])
                {
                    slack[v] = gap;
                    pre[v] = x;
                    if (slack[v] == 0)
                    {
                        visy[v] = true;
                        if (matchR[v] == -1)
                        {
                            // 找到增广路，回溯更新匹配
                            int cur = v;
                            while (cur != -1)
                            {
                                int x = pre[cur];
                                int nxt = matchL[x];
                                matchR[cur] = x;
                                matchL[x] = cur;
                                cur = nxt;
                            }
                            return true;
                        }
                        else
                        {
                            int nxt = matchR[v];
                            visx[nxt] = true;
                            q.push(nxt);
                        }
                    }
                }
            }
        }

        // 队列空，需要调整顶标
        int d = INF;
        for (int v = 0; v < K; ++v)
        {
            if (!visy[v] && slack[v] < d)
                d = slack[v];
        }
        if (d == INF)
            return false; // 理论上不会发生，除非无解

        // 调整顶标
        for (int i = 0; i < n; ++i)
        {
            if (visx[i])
                lx[i] -= d;
        }
        for (int v = 0; v < K; ++v)
        {
            if (visy[v])
                ly[v] += d;
            else
                slack[v] -= d;
        }

        // 把 slack 变为 0 的右部点加入交错树
        for (int v = 0; v < K; ++v)
        {
            if (!visy[v] && slack[v] == 0)
            {
                visy[v] = true;
                if (matchR[v] == -1)
                {
                    // 增广
                    int cur = v;
                    while (cur != -1)
                    {
                        int x = pre[cur];
                        int nxt = matchL[x];
                        matchR[cur] = x;
                        matchL[x] = cur;
                        cur = nxt;
                    }
                    return true;
                }
                else
                {
                    int nxt = matchR[v];
                    visx[nxt] = true;
                    q.push(nxt);
                }
            }
        }
    }
}

int main()
{
    // ============================================================
    // 这里假设你已经完成了以下预处理：
    // 1. 读入 n；
    // 2. 对每个左部点，找出它权重最高的 n 个右部点（全局 ID）；
    // 3. 收集所有出现过的右部点全局 ID，去重并分配局部编号 0..K-1；
    // 4. 构建 adj[u]，存储 {局部编号, 权重}。
    // ============================================================
    // 下面仅做演示，手动构造一个简单例子：
    n = 3;
    // 假设候选边如下（局部右部点 id 0,1,2,3）：
    adj = {
        {{0, 10}, {1, 5}, {2, 8}},
        {{1, 7}, {2, 6}, {3, 9}},
        {{0, 4}, {3, 10}, {2, 3}}};
    K = 4; // 右部点局部数量

    // 初始化
    lx.assign(n, 0);
    ly.assign(K, 0);
    matchL.assign(n, -1);
    matchR.assign(K, -1);
    slack.assign(K, INF);
    pre.assign(K, -1);
    visx.assign(n, false);
    visy.assign(K, false);

    // 初始顶标：lx[u] = 该左部点候选边中的最大权重
    for (int u = 0; u < n; ++u)
    {
        int maxw = 0;
        for (auto &[v, w] : adj[u])
            maxw = max(maxw, w);
        lx[u] = maxw;
    }

    // 对每个左部点依次增广
    for (int u = 0; u < n; ++u)
    {
        bfs(u);
    }

    // 计算总权并输出匹配
    int total = 0;
    for (int u = 0; u < n; ++u)
    {
        int v = matchL[u];
        for (auto &[vv, w] : adj[u])
        {
            if (vv == v)
            {
                total += w;
                break;
            }
        }
    }

    cout << "Max total weight = " << total << endl;
    for (int u = 0; u < n; ++u)
    {
        cout << "Left " << u << " -> Right " << matchL[u] << endl;
    }

    return 0;
}