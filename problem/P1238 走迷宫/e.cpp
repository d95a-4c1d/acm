#include <iostream>
using namespace std;

const int MAXN = 1e6 + 5;
int a[MAXN];

int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i<= n; ++i)
        cin >> a[i];

    int m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        int k, cnt = 0;
        cin >> k;
        for (int j = 1; j <= n; j++)
            if (a[j] == k)
                ++cnt;
        cout << cnt << endl;
    }
}