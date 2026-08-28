#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1), d(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        ++d[x], ++d[y];
    }
    int maxx = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i] != 1 && a[i] > maxx)
            maxx = a[i];
    int st = 0, ed = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i] == 1)
        {
            if (a[i] > st)
                ed = st, st = a[i];
            else if (a[i] > ed)
                ed = a[i];
        }
    if (ed > maxx)
        maxx = ed;
    cout << maxx;
    return 0;
    
}