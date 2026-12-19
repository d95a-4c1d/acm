#include <cstdio>
int N, K;
int getbit(int x, int pos)
{
    return (x & (1 << pos)) >> pos;
}
int state[1 << 9], cntstate;
void genstate(void)
{
    for(int s = 0; s < (1 << N); s++)
    {
        for(int i = 0; i < (N-1); i++)
        {
            if(getbit(s, i) & getbit(s, i+1)) state[cntstate++] = s;
        }
    }
}
bool check(int s1, int s2)
{
    return(!(s1 & s2) && !(s1 & (s2 >> 1)) && !(s1 && (s2 << 1)));
}
int dp[10][1 << 9];
int main(void)
{
    scanf("%d%d", &N, &K);
    genstate();
    for(int i = 0; i < cntstate; i++)
    {
        dp[1][state[i]] = 1;
    }
    for(int i = 2; i <= N; i++)
    {
        for(int j = 0; j < cntstate; j++)
        {
            for(int k = 0; k < cntstate; k++)
            {
                if(check(state[j], state[k])) dp[i][state[j]] += dp[i-1][state[k]];
            }
        }
    }
    int ans = 0;
    for(int i = 0; i < cntstate; i++) ans += dp[N][state[i]];
    return printf("%d\n", ans), 0;
}