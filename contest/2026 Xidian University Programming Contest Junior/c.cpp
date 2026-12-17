#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <numeric>

template <typename T>
using V = std::vector<T>;

template <typename T1, typename T2>
using P = std::pair<T1, T2>;

using ll = long long;

int main(void)
{
    using std::cin, std::cout;
    int n;
    cin >> n;
    V<int> x;
    cin.ignore();
    std::string s;
    getline(cin, s);
    for (int i = 0; i < n; ++i)
        if (s[i] == 'x')
            x.push_back(i);
    int r = x.size() - 1;
    int mid = std::midpoint(0, r);
    ll ans = 0;
    for (int i = 0; i < mid; ++i)
        ans += x[mid] - x[i] - i - 1;
    for (int i = 0; r - i > mid; ++i)
        ans += x[r - i] - x[mid] - i - 1;
    cout << ans << '\n';
}