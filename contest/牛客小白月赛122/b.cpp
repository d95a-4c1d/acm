#include <iostream>
#include <algorithm>
using namespace std;

int main(void)
{
    int T;
    cin >> T;

    while (T--)
    {
        int n, k, cnt1 = 0, cnt0;
        cin >> n >> k;

        for (int i = 0, v; i < n; ++i)
            cin >> v, cnt1 += v;
    
        cnt0 = n - cnt1;

        if (cnt0 == 0 || cnt1 == 0)
        {
            cout << 0 << '\n';
            continue;
        }
        
        int ans0 = cnt0 >= k ? 0 : 1;
        int ans1 = cnt1 >  k - (k + 1) / 2 ? 0 : 1;
        cout << min(ans0, ans1) << '\n';
    }
}