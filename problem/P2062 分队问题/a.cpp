#include <vector>
#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> v(n);
    for (auto &it : v)
        cin >> it;
    sort(v.begin(), v.end(), greater<>());

    int ans = 0;
    for (auto it = v.begin(); it != v.end();)
    {
        if (it + *it <= v.end())
            ++ans, it += max(*it, 1);
        else
            ++it;
    }
    cout << ans;
}