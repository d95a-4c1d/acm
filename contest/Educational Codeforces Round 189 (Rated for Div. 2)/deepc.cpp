#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
 
int main(void)
{
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        string a, b;
        cin >> a >> b;
 
        int f = (a[0] != b[0]);
        int g = 0, h = 0;
        for (int i = 1; i < n; ++i) {
            h = g;
            g = f;
            int cost0 = (a[i] != a[i-1]) + (b[i] != b[i-1]);
            int cost1 = (a[i] != b[i]);
            f = min(g + cost1, h + cost0);
        }
        cout << f << '\n';
    }
    return 0;
}