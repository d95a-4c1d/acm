#include <cstdio>
#include <cstring>
#include <algorithm>
#include <map>
#include <utility>

const int MAXN = 1e5 + 5;

char x[MAXN];
int a[MAXN];
int *f[4];
int g[4] = {3, 2, 1, 0};

int main(void)
{
    scanf("%s", x);
    int n = strlen(x);
    std::map<char, int> mp, mp2;
    mp['A'] = 0, mp['C'] = 1, mp['G'] = 2, mp['T'] = 3;
    mp2[0] = 'A', mp2[1] = 'C', mp2[2] = 'G', mp2[3] = 'T';
    for(int i = 0; i < n; ++i) a[i] = mp[x[i]];
    int *ml = a + n + 1, *mr = ml;
    for(int *r = a; r < a + n; ++r)
    {
        switch(*r)
        {
            case 3: if(!f[2]) f[2] = r;
            case 2: if(!f[1]) f[1] = r;
            case 1: if(!f[0]) f[0] = r;
        }
        int gr = g[*r];
        if(!f[gr]) continue;
        if(f[gr] < ml) ml = f[gr], mr = r;
        else if(f[gr] == ml)
        {
            int *pcur = r, *ppre = mr;
            while(*pcur == *ppre && ppre > ml) --pcur, --ppre;
            if(ppre == ml)
            {
                ppre = mr + 1;
                while(*pcur == *ppre && pcur > ml) --pcur, ++ppre;
                if(*pcur < *ppre) ml = f[gr], mr = r;
            }
            else if(g[*pcur] < g[*ppre]) ml = f[gr], mr = r;
        }
    }
    std::reverse(ml, mr + 1);
    for(int *i = ml; i <= mr; ++i) *i = g[*i];
    for(int i = 0; i < n; ++i) x[i] = mp2[a[i]];
    return printf("%s", x), 0;
}