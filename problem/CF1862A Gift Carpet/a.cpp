#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main(void)
{
    int t;
    cin >> t;

    while (t--)
    {
        int n, m;
        cin >> n >> m;
        vector<string> v(n);
        for (auto &s : v)
            cin >> s;
        
        int i = 0;
        for (int j = 0; j < m; ++j)
            for (int k = 0; k < n; ++k)
                if (i < 4 && v[k][j] == "vika"[i] && ++i)
                    break;
        
        cout << (i == 4 ? "YES" : "NO") << endl;
    }

    return 0;
}