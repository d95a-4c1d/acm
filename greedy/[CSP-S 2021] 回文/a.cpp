#include <cstdio>
#include <algorithm>

#define begin (a + 1)
#define end (a + 2 * n)

const int MAXN = 1e5 + 5;

int a[2 * MAXN], n;
char ans[2 * MAXN];

bool solve(void)
{
    int *lt = begin, *lb = begin + 1, *rb, *rt = end;
    char *outl = ans, *outr = ans + 2 * n - 1;
    while(*lb != *lt) ++lb;
    rb = lb + 1;
    while(true)
    {
        if(lt < lb && *lt == *lb) *outl = *outr = 'L', ++lt, --lb;
        else if(lt <= lb && rb <= rt && *lt == *rb) *outl = 'L', *outr = 'R', ++lt, ++rb;
        else if(lt <= lb && rb <= rt && *rt == *lb) *outl = 'R', *outr = 'L', --rt, --lb;
        else if(rb < rt && *rt == *rb) *outl = *outr = 'R', --rt, ++rb;
        else if(lt > lb && rb > rt) return true;
        else return false;
        ++outl, --outr;
    }
}

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        scanf("%d", &n), ans[2 * n] = '\0';
        for(int *p = begin; p <= end; ++p) scanf("%d", p);
        if(!solve())
        {
            std::reverse(a + 1, a + 2 * n + 1);
            if(!solve()) printf("-1\n");
            else
            {
                for(char *p = ans; p < ans + 2 * n; ++p)
                    *p = *p == 'L' ? 'R' : 'L';
                ans[2*n-1] = 'L', printf("%s\n", ans);
            }
        }
        else ans[2*n-1] = 'L', printf("%s\n", ans);
    }
    return 0;
}