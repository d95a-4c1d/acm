#include <iostream>
#define int long long

signed main(void)
{
    int A, M, L, R;
    std::cin >> A >> M >> L >> R;
    L -= A, R -= A;
    int ans = 0;
    if(R < 0) ++R;
    else if(L > 0) --L;
    else ++ans;
    ans += R / M - L / M;
    return std::cout << ans, 0;
}