#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

int main(void)
{
    int n, P;
    cin >> n >> P;
    vector<pair<int, int>> v(n);
    for (auto &[b, a] : v)
        cin >> a >> b;

    int fuel = v[P - 1].second, cnt = 1;
    v[P - 1].second = 0;
    sort(v.begin(), v.end());
    for (auto [b, a] : v)
    {
        if (fuel < b)
            break;
        if (a - b >= 0)
        {
            fuel += a - b;
            ++cnt;
        }
    }
    cout << fuel << endl << cnt;
}