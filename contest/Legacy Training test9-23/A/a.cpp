#include <cstdio>
#include <map>
#include <set>
#include <array>

struct pos
{
    int x, y;
    pos nbr(int dir)
    {
        switch(dir)
        {
            case 0: return pos{x - 1, y - 1};
            case 1: return pos{x - 1, y};
            case 2: return pos{x, y - 1};
            case 3: return pos{x + 1, y + 1};
            case 4: return pos{x + 1, y};
            case 5: return pos{x, y + 1};
            default: return pos{114514, 1919810};
        }
    }
    bool operator < (const pos &a) const
    {
        if(x == a.x) return y < a.y;
        else return x < a.x;
    }
};

std::set<pos> pics;
std::map<pos, std::set<pos>> rch;

pos dfs(pos u, int dir)
{
    if(pics.count(u) && dir < 6) return dfs(u.nbr(dir), dir);
    if(rch.count(u)) return u;
    rch[u].insert(u);
    for(int i = 0; i < 6; ++i)
    {
        if(i == dir || !pics.count(u.nbr(i))) continue;
        pos v = dfs(u.nbr(i), i);
        for(auto i : rch[v]) rch[u].insert(i);
    }
    return u;
}

int main(void)
{
    int n;
    scanf("%d", &n);
    while(n--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        pics.insert(pos{x, y});
    }
    for(auto i : pics) dfs(i, 6), printf("%lld\n", rch[i].size() - 1);
    return 0;
}