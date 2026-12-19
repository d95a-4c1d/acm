#include <cstdio>

const int MAXN = 6e6;
int tr[MAXN][2], cnt;

void insert(int s)
{
    int u = 0;
    for(int i = 30; i >= 0; i--)
    {
        int b = (s >> i) & 1;
        if(!tr[u][b]) tr[u][b] = ++cnt;
        u = tr[u][b];
    }
}

int findxormax(int s)
{
    int u = 0;
    int ans = 0;
    for(int i = 30; i >= 0; i--)
    {
        int b = ((s >> i) & 1) ^ 1;
        if(tr[u][b]) u = tr[u][b], ans |= b << i;
        else u = tr[u][b^1], ans |= (b^1) << i;
    }
    return ans;
}

int main(void)
{
    ;
}