#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
using namespace std;

using iiii = tuple<int, int, int, int>;

int r, c;
vector<string> a;

bool check(int i, int j)
{
    return a[i][j] == '.' && 1 <= i && i <= r && 1 <= j && j <= c;
}

int main(void)
{
    cin >> r >> c;
    a.resize(r + 1);
    for (int i = 1; i <= r; ++i)
        cin >> a[i];
    queue<iii> q;
    q.push({1, 1, 0});
    while (!q.empty())
    {
        auto [i, j, d, p] = q.front();
        a[i][j] = '*';
        q.pop();
        if (i == r && j == c && d <= 100000)
        {
            cout << ""
            goto end;
        }
        if (check(i, j))
            q.push({i, j, d + 1});
    }

    end:
    return 0;
}