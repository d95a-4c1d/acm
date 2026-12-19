#include <iostream>
using namespace std;

int a[1005][3];

bool check(int i, int j)
{
    int ti = a[i][0] + a[i][1] + a[i][2];
    int tj = a[j][0] + a[j][1] + a[j][2];
    int dt = abs(ti - tj);
    int dc = abs(a[i][0] - a[j][0]);
    int dm = abs(a[i][1] - a[j][1]);
    int de = abs(a[i][2] - a[j][2]);
    return dt <= 10 && dc <= 5 && dm <= 5 && de <= 5;
}

int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i][0] >> a[i][1] >> a[i][2];

    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (check(i, j))
                ++cnt;
    cout << cnt;
}