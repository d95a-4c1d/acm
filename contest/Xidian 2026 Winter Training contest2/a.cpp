#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> e(n + 1);
    vector<int> a(n + 1), w(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1, u, v; i <= m; ++i)
        cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
    
    int maxx = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i] > maxx && e[i].size() != 1)
            maxx = a[i];
    
    for (int i = 1; i <= n; ++i)
        if (e[i].size() == 1)
        {
            int p =  e[i].front();
            if (a[i] > a[w[p]])
                w[p] = i;
        }

    for (int i = 1; i <= n; ++i)
        if (w[i])
            a[w[i]] = 0;
        
    for (int i = 1; i <= n; ++i)
        if (e[i].size() == 1 && a[i] > maxx)
            maxx = a[i];

    cout << maxx << endl;
    return 0;
}