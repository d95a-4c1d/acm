#include <cstdio>
#include <cstring>
const int MAXN = 5e4+114;
const int INF = 0x3f3f3f3f;
int min[MAXN / 2];
int minn[MAXN / 2];

int main(void)
{
    int t;
    scanf("%d", &t);
    while(t--)
    {
        int n;
        scanf("%d", &n);
        memset(min, INF, sizeof min);
        memset(minn, INF, sizeof minn);
        for(int i = 1; i <= n; i++)
        {
            int m;
            scanf("%d", &m);
            while(m--)
            {
                int a;
                scanf("%d", &a);
                if(a < min[i]) minn[i] = min[i], min[i] = a;
                else if(a < minn[i]) minn[i] = a;
            }
        }
        int minx = INF, minnx = INF, minnsum = 0;
        for(int i = 1; i <= n; i++)
        {
            if(min[i] < minx) minx = min[i];
            if(minn[i] < minnx) minnx = minn[i];
            minnsum += minn[i];
        }
        printf("%d\n", minx + minnsum - minnx);
    }
    return 0;
}