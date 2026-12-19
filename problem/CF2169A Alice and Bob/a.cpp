#include <iostream>
using std::cin, std::cout;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n, a, less = 0, more = 0;
        cin >> n >> a;
        for (int i = 0; i < n; ++i)
        {
            int v;
            cin >> v;
            if (v < a)
                ++less;
            else if (v > a)
                ++more;
        }
        cout << (less > more ? a - 1 : a + 1) << '\n';
    }
}