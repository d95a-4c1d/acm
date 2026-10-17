#include <iostream>
#include <bitset>
using namespace std;
using ll = long long;

const int N = 16;
const ll INF = 0x3f3f3f3f3f3f3f;
int n, a[N][N];
ll val[1 << N], dp[1 << N];

void input(void)
{
    cin >> n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> a[i][j];
}

void init_val(void)
{
    for (int S = 0; S < (1 << n); ++S)
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if ((S & (1 << i)) != 0 && (S & (1 << j)) != 0)
                    val[S] += a[i][j];
}

void run_dp(void)
{
    fill(dp + 1, dp + (1 << n), -INF);
    for (int S = 0; S < (1 << n); ++S)
        for (int T = S; T; T = (T - 1) & S)
            dp[S] = max(dp[S], dp[S ^ T] + val[T]);
}

void output(void)
{
    cout << dp[(1 << n) - 1] << '\n';
}

int main(void)
{
    input();
    init_val();
    run_dp();
    output();
}