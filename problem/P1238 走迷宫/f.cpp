#include <iostream>
using namespace std;

const int MAXN = 1e6 + 5;
int cnt[MAXN];

int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        cnt[a]++;
    }

    int m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        cin >> k;
        cout << cnt[k];
    }
}