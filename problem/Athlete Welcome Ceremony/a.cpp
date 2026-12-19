#include <iostream>
#include <string>
#include <algorithm>
#include <cstring>
#include <tuple>
#include <map>
using namespace std;

const int P = 1e9 + 7;
struct Int
{
    int x;
    Int() = default;
    Int(int a) : x(a) {}
    friend Int operator+(Int a, Int b) { return {(a.x + b.x) % P}; }
    friend Int operator-(Int a, Int b) { return {(P + a.x - b.x) % P}; }
    friend Int operator*(Int a, Int b) { return {(int)((1ll * a.x * b.x) % P)}; }
    Int &operator+=(Int a) { return *this = *this + a; }
    Int &operator-=(Int a) { return *this = *this - a; }
    Int &operator*=(Int a) { return *this = *this * a; }
};

using t5i = tuple<int, int, int, int, int>;

Int qpow(Int x, int k)
{
    Int ans = 1;
    while (k)
    {
        if (k & 1)
            ans *= x;
        x *= x, k >>= 1;
    }
    return ans;
}

Int inv(Int x) { return qpow(x, P - 2); }

const int N = 305;
Int f[N][N][N][4];
bool vis[N][N][N][4];

void init(void)
{
}

Int dfs(int x, int y, int z, int w)
{
    if (vis[x][y][z][w])
        return f[x][y][z][w];
    vis[x][y][z][w] = true;
    Int &ans = f[x][y][z][w];
    if (w == 3)
    {
        ans += dfs(x, y, z, 0);
        ans += dfs(x, y, z, 1);
        ans += dfs(x, y, z, 2);

        ans += dfs(x - 1, y, z, 3);
        ans += dfs(x, y - 1, z, 3);
        ans += dfs(x, y, z - 1, 3);

        ans -= dfs(x - 1, y - 1, z, 3);
        ans -= dfs(x - 1, y, z - 1, 3);
        ans -= dfs(x, y - 1, z - 1, 3);

        ans += dfs(x - 1, y - 1, z - 1, 3);
        return ans;
    }
    if (s[i] != '?')
    if (w == 0) return ans = dfs(x - 1, y, z, 1) + dfs(x - 1, y, z, 2);
    if (w == 1) return ans = dfs(x, y - 1, z, 0) + dfs(x, y - 1, z, 2);
    if (w == 2) return ans = dfs(x, y, z - 1, 0) + dfs(x, y, z - 1, 1);
    return 0;
}