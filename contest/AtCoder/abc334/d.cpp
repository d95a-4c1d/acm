#include <cstdio>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

signed main(void)
{
    int N, Q;
    scanf("%lld%lld", &N, &Q);
    vector<int> R(N);
    for(int &i : R) scanf("%lld", &i);
    sort(R.begin(), R.end());
    vector<int> C(N); C[0] = R[0];
    for(int i = 1; i < N; ++i) C[i] = C[i-1] + R[i];
    while(Q--)
    {
        int X;
        scanf("%lld", &X);
        printf("%lld\n", (int)(lower_bound(C.begin(), C.end(), X + 1) - C.begin()));
    }
    return 0;
}