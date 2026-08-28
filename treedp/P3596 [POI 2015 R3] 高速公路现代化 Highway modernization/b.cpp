
#include <iostream>
#include <vector>
using namespace std;

int n;
vector<int> a;
vector<vector<int>> ans;

// 决定第i个放的数
void dfs(int i)
{
    if (i == 11)
    {
        int sum = 0;
        for (int i = 0 ; i < 10; ++i)
            sum += a[i];
        if (sum == n)
            ans.push_back(a);
        return;
    }

    for (int j = 1; j <= 3; ++j)
        a.push_back(j), dfs(i + 1), a.pop_back();
}

int main(void)
{
    cin >> n;
    dfs(1);
    cout << ans.size() << '\n';
    for (int i = 0; i < ans.size(); ++i)
    {
        for (int j = 0; j < 10; ++j)
            cout << ans[i][j] << ' ';
        cout << '\n';
    }
}