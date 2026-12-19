#include <algorithm>
#include <cstdio>
#include <cstring>

int pw(int x, int k)
{
    int ans = 1, tmp = x;
    while(k)
    {
        if(k & 1) ans *= tmp;
        tmp *= tmp, k >>= 1;
    }
    return ans;
}

int gcd(int a, int b){ return b == 0 ? a : gcd(b, a % b);}

struct solution
{
    int m;
    char s[20], len;
    int mp[128], cnt;
    int c[16], pm[16];
    int ans;

    int hash(char c)
    {
        if(mp[c] == -1) mp[c] = cnt++;
        return mp[c];
    }

    void in(void)
    {
        m = len = cnt = ans = 0;
        memset(mp, (unsigned char)-1, sizeof mp);
        memset(c, (unsigned char)0, sizeof c);
        scanf("%d%s", &m, s);
    }

    void genc(void)
    {
        len = strlen(s);
        for(int i = 0; i < len; i++)
            c[hash(s[i])] += pw(m, len - i - 1);
    }

    void genans(void)
    {
        for(int i = 0; i < cnt; i++) pm[i] = i;
        int a = 0, b = 0;
        for(int i = 0; i < cnt; i++) a += pm[i] * c[i];
        std::next_permutation(pm, pm + cnt);
        for(int i = 0; i < cnt; i++) b += pm[i] * c[i];
        ans = gcd(a, b);
    }

    void out(void){printf("%d\n", ans);}
} s;

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        s.in();
        s.genc();
        s.genans();
        s.out();
    }
    return 0;
}