#include <cstdio>
#include <set>
#include <vector>
using namespace std;

struct snake
{
    int strength, id;
    bool operator < (const snake &x) const
    {
        return strength != x.strength ? strength < x.strength : id < x.id;
    }
    bool operator > (const snake &x) const
    {
        return strength != x.strength ? strength > x.strength : id > x.id;
    }
    snake operator - (const snake &x) const
    {
        return snake{strength - x.strength, id};
    }
};

bool stage1(const set<snake> &snakes)
{
    if(snakes.size() == 1) return false;
    if(snakes.size() == 2) return true;
    auto strongest = --snakes.cend();
    auto weakest = snakes.cbegin();
    auto se_weakest = ++snakes.cbegin();
    return *strongest - *weakest > *se_weakest;
}

void eat(set<snake> &snakes)
{
    auto strongest = --snakes.cend();
    auto weakest = snakes.cbegin();
    snake newsnake = *strongest - *weakest;
    snakes.erase(strongest), snakes.erase(weakest);
    snakes.insert(newsnake);
}

int solve(const vector<snake> &v)
{
    set<snake> snakes(++v.begin(), v.end());
    while(stage1(snakes)) eat(snakes);
    if(snakes.size() == 1) return 1;
    int cnt = 0, ans = snakes.size();
    while(!stage1(snakes)) ++cnt, eat(snakes);
    return ans - ((cnt & 1) ^ 1);
}

int main(void)
{
    int T;
    scanf("%d", &T), --T;
    int n;
    scanf("%d", &n);
    vector<snake> snakes(n + 1);
    for(int i = 1; i <= n; ++i)
    {
        int strength;
        scanf("%d", &strength);
        snakes[i] = snake{strength, i};
    }
    printf("%d\n", solve(snakes));
    while(T--)
    {
        int k;
        scanf("%d", &k);
        while(k--)
        {
            int x, y;
            scanf("%d%d", &x, &y);
            snakes[x] = snake{y, x};
        }
        printf("%d\n", solve(snakes));
    }
    return 0;
}