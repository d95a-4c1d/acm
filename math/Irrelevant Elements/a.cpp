#include <cmath>
#include <iostream>
#include <vector>
#include <bitset>
#include <utility>
using namespace std;
const int MAXN = 1e5 + 5;

vector<pair<int, int>> cal(int m)
{
    vector<pair<int, int>> v;
    for(int i = 2; i <= sqrt(m); ++i)
    {
        if(m % i == 0) v.push_back({i, 0});
        while(m % i == 0) m /= i, ++v.back().second;
        if(m == 1) break;
    }
    if(m != 1) v.push_back({m, 1});
    return v;
}

vector<int> solve(int n, int m)
{
    auto primes = cal(m);
    vector<int> ans;
    static bitset<MAXN> flag;
    flag.set(0);
    for(auto i : primes)
    {
        int cnte = 0;
        for(int j = 1; j <= (n + 1) / 2; ++j)
        {
            int a = n - j + 1, b = j;
            while(a % i.first == 0) a /= i.first, ++cnte;
            while(b % i.first == 0) b /= i.first, --cnte;
            if(cnte < i.second) flag[j] = flag[n - j] = 1;
        }
    }
    for(int i = 1; i < n; ++i) if(!flag[i]) ans.push_back(i + 1);
    return ans;
}

int main(void)
{
    int n, m;
    cin >> n >> m;
    auto ans = solve(n - 1, m);
    cout << ans.size() << endl;
    for(int i = 0; i + 1 < ans.size(); ++i) cout << ans[i] << " ";
    return cout << ans.back() << endl, 0;
}