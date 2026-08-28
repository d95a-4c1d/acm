#include <iostream>
#include <algorithm>

int main(void)
{
    int t;
    std::cin >> t;
    while(t--)
    {
        int n, m, k;
        std::cin >> n >> m >> k;
        int ans1 = 1, ans2 = std::max(n - 1, m) + m / n, ans3 = std::max(0, m - ans2);
        if(k == 1) std::cout << ans1 << '\n';
        else if(k == 2) std::cout << ans2 << '\n';
        else if(k == 3) std::cout << ans3 << '\n';
        else std::cout << 0 << '\n';
    }
    return 0;
}