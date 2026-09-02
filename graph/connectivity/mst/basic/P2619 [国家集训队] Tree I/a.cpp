#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
using namespace std;

vector<int> fa;

int root(int);
void merge(int, int);
bool query(int, int);

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int V, E, lim[2];

    cin >> V >> E >> lim[0];
    lim[1] = V - 1 - lim[0];
    fa.resize(V);
    for (int i = 0; i < V; ++i)
        fa[i] = i;

    vector<tuple<int, int, int, int>> edges(E);
    for (auto &[c, col, s, t] : edges)
        cin >> s >> t >> c >> col;
    
    sort(edges.begin(), edges.end());

    long long ans = 0;
    for (auto &[c, col, s, t] : edges)
    {
        if (query(s, t))
            continue;
        
        if (lim[col])
        {
            merge(s, t);
            --lim[col];
            ans += c;
        }

        if (!lim[0] && !lim[1])
            break;
    }
    
    cout << ans;
}

int root(int x)
{
    return fa[x] == x ? x : fa[x] = root(fa[x]);
}

void merge(int x, int y)
{
    int rtx = root(x), rty = root(y);
    fa[rtx] = rty;
}

bool query(int x, int y)
{
    return root(x) == root(y);
}