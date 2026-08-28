#include <cstdio>
#include <cmath>
#include <unordered_map>
const int MAXN = 1e5;
int pri[MAXN], vis[MAXN], cntpri;
std::unordered_map<int, int> mp;

void genpri(void)
{
    for(int i = 2; i < MAXN; i++)
    {
        if(!vis[i]) pri[++cntpri] = i;
        for(int j = 1; j <= cntpri && i * pri[j] < MAXN; j++)
        {
            vis[i * pri[j]] = 1;
            if(i % pri[j] == 0) break;
        }
    }
}

int main(void)
{
    genpri();
    int T; scanf("%d", &T);
    while(T--)
    {
        mp.clear();
        int n; scanf("%d", &n);
        for(int i = 1; i <= n; i++)
        {
            int a; scanf("%d", &a);
            if(!vis[a])
            {
                mp[a]++;
                continue;
            }
            int qa = sqrt(a);
            for(int j = 1; j <= cntpri && pri[j] <= qa; j++)
            {
                if(a % pri[j] == 0)
                {
                    mp[pri[j]]++;
                    if(a / pri[j] != pri[j]) mp[a / pri[j]]++;
                }
            }
        }
        bool flag = true;
        for(auto i : mp)
        {
            if(i.second > 1 && i.first != 1)
            {
                flag = false;
                break;
            }
        }
        puts(flag ? "YES" : "NO");
    }
    return 0;
}