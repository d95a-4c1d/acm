#include <cstdio>

const int MAXN = 1e3 + 5;
const int MAXM = 1e3 + 5;

char A[MAXN][MAXM];
char B[MAXN][MAXM];

int n, m;

int main(void)
{
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; ++i)
        scanf("%s", A[i] + 1);
    for(int i = 1; i <= n; ++i)
        scanf("%s", B[i] + 1);
    int diff = 0;
    for(int i = 1; i <= n; ++i)
      for(int j = 1; j <= m; ++j)
        if(A[i][j] != B[i][j]) ++diff;
    if(2 * diff > n * m)
      for(int i = 1; i <= n; ++i)
        for(int j = 1; j <= m; ++j)
          A[i][j] ^= '.' ^ 'X';
    for(int i = 1; i <= n; ++i)
        printf("%s\n", A[i] + 1);
    return 0;
}