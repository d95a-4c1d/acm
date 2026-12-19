#include <cstdio>
#include <cstring>

const int MAXN = 1e6 + 5;
const int p = 998244353;

int lens, lent;
char s[MAXN], t[MAXN];

int w[MAXN];
int f[MAXN];

void in(void)
{
    scanf("%s%s", s, t);
    lens = strlen(s), lent = strlen(t);
}

void genw(void)
{
    for(int i = 0; i < lens; i++)
    {
        int miss = 0;
        for(int j = 0; j < lens; j++)
        {
            if(t[j - i] != s[j]) miss++;
            if(miss > 1)
            {
                w[i] = j;
                break;
            }
        }
    }
}

int c[MAXN];
void init(void){memset(c, 0, sizeof c);}
int lowbit(int x){ return x&-x;}
void add(int i, int x)
{
    i++;
    while(i <= lens)
    {
        c[i] += x;
        c[i] %= p;
        i += lowbit(i);
    }
}
int sum(int i)
{
    i++;
    int x = 0;
    while(i > 0)
    {
        x += c[i];
        x %= p;
        i -= lowbit(i);
    }
    return x;
}

int ans;
void dp(void)
{
    add(0, 1);
    for(int i = 0; i <= lens; i++)
    {
        long long a = 1ll * f[lens - 1] * i * i;
        ans = (ans + a) % p;
        for(int j = lens - 1; j >= i - 1; j--) f[j] = sum(j);
        init();
        for(int j = lens - 1; j >= i - 1; j--)
            if(j < lens - 1) add(j+1, f[j]), add(w[j+1], -f[j]);
    }
}


int main(void)
{
    return in(), genw(), dp(), printf("%d", ans), 0;
}