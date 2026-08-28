#include <iostream>
#include <utility>
#include <algorithm>
using namespace std;
pair<int, int> v[(int)1e5+5];
int main(void)
{
    int T;
    cin >> T;
    while(T--)
    {
        int n, p;
        cin >> n >> p;
        for(int i = 0; i < n; ++i) cin >> v[i].second;
        for(int i = 0; i < n; ++i) cin >> v[i].first;
        v[n] = {p, n};
        sort(v, v + n + 1);
        long long ans = p, cnt = 1;
        for(auto *i = v; i <= v + n; ++i)
            if(cnt + i->second < n)
                cnt += i->second, ans += i->second * i->first;
            else {ans += (n - cnt) * i->first; break;}
        cout << ans << endl;
    }
    return 0;
}