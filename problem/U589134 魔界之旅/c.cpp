#include <iostream>
#include <vector>
using namespace std;

const int N = 1e8;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    vector<int> pri;
    vector<bool> vis(N + 1);

    int n, q;
    cin >> n >> q;

    for (int i = 2; i <= N; ++i)
        if (!vis[i])
        {
            pri.push_back(i);
            for (int j = 2; j * i <= N; ++j)
                vis[j * i] = true;
        }
    
    while (q--)
    {
        int k;
        cin >> k;
        cout << pri[k - 1] << '\n';
    }
    return 0;
}