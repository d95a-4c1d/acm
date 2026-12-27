#include <iostream>

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int T;
    cin >> T;
    while (T--)
    {
        int a, d, l, r, k;
        cin >> a >> d >> l >> r >> k;
        int now = 0, t = 0;
        while (t < k)
        {
            now += t == 0 ? a : d;
            if (l <= now && now <= r)
                now = r + 1;
            // Ring!
            ++t;
        }
        cout << now << '\n';
    }
}