#include <cstdio>
#include <cstring>
#include <vector>
#include <utility>
#include <algorithm>
typedef std::pair<int, int> pr;
const int MAXN = (1<<16) + 5;

char S[20];
std::vector<pr> ans;

int blk[40][40], vis[40][40], ansed[40][40];
bool exist(pr pos, int g[40][40])
{
    pos.first += 20, pos.second += 20;
    return g[pos.first][pos.second];
}
void insert(pr pos, int g[40][40])
{
    pos.first += 20, pos.second += 20;
    g[pos.first][pos.second] = 1;
}

int main(void)
{
    int m;
    scanf("%d%s", &m, S);
    int lim = 1 << m;
    for(int i = 0; i < lim; i++)
    {
        pr pos = std::make_pair(0, 0);
        memset(vis, 0, sizeof vis);
        memset(blk, 0, sizeof blk);
        insert({0, 0}, vis);
        for(int j = 0; j < m; j++)
        {
            auto bak = pos;
            switch (S[j])
            {
            case 'U':
                pos.second++;
                break;
            case 'D':
                pos.second--;
                break;
            case 'R':
                pos.first++;
                break;
            case 'L':
                pos.first--;
                break;
            }
            if(exist(pos, vis)) continue;
            if((((1 << j) & i) == 0 || exist(pos, blk))) insert(pos, blk), pos = bak;
            insert(pos, vis);
        }
        if(!exist(pos, ansed)) ans.push_back(pos), insert(pos, ansed);
    }
    std::sort(ans.begin(), ans.end());
    printf("%lld\n", ans.size());
    for(auto i : ans) printf("%d %d\n", i.first, i.second);
    return 0;
}