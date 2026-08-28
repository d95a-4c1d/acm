#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    int H, W;
    scanf("%d%d", &H, &W);
    vector<string> map(H);
    for(auto &row : map) cin >> row;
    int cnt = 0;
    vector<vector<int>> id(H, vector<int>(W));
    function<void(int, int)> dfs = [&](int i, int j)
    {
        if(
            i < 0 || j < 0 ||
            i > H || j > W ||
            map[i][j] == '.'
        ) return;
        id[i][j] = cnt;
        dfs(i + 1, j);
        dfs(i, j + 1);
        dfs(i - 1, j);
        dfs(i, j - 1);
    };
    for(int i = 0; i < H; ++i)
        for(int j = 0; j < W; ++j)
            if(!id[i][j]) ++cnt, dfs(i, j);
    int red = 0, sum = 0;
    auto getcon = [&](int i, int j)
    {
           
    };
    for(int i = 0; i < H; ++i)
        for(int j = 0; j < W; ++j)
            if(map[i][j] == '.')
            {
                ++red;

            }
}