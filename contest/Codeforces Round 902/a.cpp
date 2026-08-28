#include <iostream>

int main(void)
{
    int T;
    std::cin >> T;
    while(T--)
    {
        int n;
        std::cin >> n;
        int ans = 0, tmp = 0;
        while(--n) std::cin >> tmp, ans -= tmp;
        std::cout << ans << '\n';
    }
    return 0;
}