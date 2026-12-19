#include <iostream>
#include <cassert>

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
    {
        int n, k;
        cin >> n >> k;
        if (n + 1 < k || n + 1 > 100)
        {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
        cout << n + 1 << '\n';
        cout << 1 << ' ';
        for (int i = 0; i < n; ++i)
            cout << (3ll << i) << ' ';
        cout << '\n';
    }
}