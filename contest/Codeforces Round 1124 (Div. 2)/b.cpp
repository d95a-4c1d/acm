#include <iostream>
#include <vector>
#include <cstring>
using namespace std;
template <typename T>
using V = vector<T>;

const int N = 729;
const int SZ = N + 1;
int anc[SZ][11];
bool vis[SZ];

int f(int x)
{
    int ans = 0;
    while (x)
    {
        int v = x % 10;
        ans += v * v;
        x /= 10;
    }
    return ans;
}

void init(void)
{
    for (int i = 1; i <= N; ++i)
        anc[i][0] = f(i);
    for (int k = 1; k <= 10; ++k)
        for (int i = 1; i <= N; ++i)
            anc[i][k] = anc[anc[i][k - 1]][k - 1];
}

bool check(int x, int y)
{
    x = f(x), y = f(y);
    return anc[x][10] == anc[y][10];
}

int main(void)
{
    init();
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        V<int> a(n);
        for (int &it : a)
            cin >> it;
        int ans = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                ans += check(a[i], a[j]);
        cout << ans << '\n';
    }
}