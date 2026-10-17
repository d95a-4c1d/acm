#include <iostream>
using namespace std;

int n;
string s;
void input(void)
{
    cin >> n >> s;
}

const int P = 1e9 + 7;
const int MAXN = 3e3 + 5;

struct
{
    struct Arr
    {
        int sum[MAXN];
        int trash;
        int &operator[](int idx)
        {
            return idx >= 0 ? sum[idx] : trash;
        }
    } sum[2];
    Arr &operator[](int idx)
    {
        return sum[idx & 1];
    }
} f, g;

void run_dp(void)
{
    f[1][0] = g[1][0] = 1;
    for (int i = 1; i < n; ++i)
    {
        for (int j = 0; j < i + 1; ++j)
            f[i + 1][j] = g[i + 1][j] = s[i - 1] == '<' ? f[i][j - 1] : g[i][j];
        for (int j = 1; j < i + 1; ++j)
            f[i + 1][j] = (f[i + 1][j] + f[i + 1][j - 1]) % P;
        for (int j = i - 1; j >= 0; --j)
            g[i + 1][j] = (g[i + 1][j] + g[i + 1][j + 1]) % P;
    }
}

void output(void)
{
    cout << f[n][n - 1] << '\n';
}

int main(void)
{
    input();
    run_dp();
    output();
}