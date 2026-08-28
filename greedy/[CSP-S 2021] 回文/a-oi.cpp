#include <cstdio>

const int MAXN = 1e5 + 5;

int a[2*MAXN];
char ans[2*MAXN];

#define begin a + 1
#define end a + 2 * n

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n;
        scanf("%d", &n);
        for(int *i = begin; i <= end; i++) scanf("%d", i);
        int *lt = begin, *lb = begin+1, *rt = end, *rb;
        char *out = ans;
        for(; *lt != *lb; lb++);
        rb = lb + 1;
        lt++, lb--;
        bool flag = true;
        while(lt <= lb && rb <= rt && flag)
        {
        	if(*lt == *lb || *lt == *rb) lt++, lb--, *(++out) = 'L';
        	else if(*rt == *rb || *rt == *lb) rt--, rb++, *(++out) = 'R';
        	else flag = false;
		}
    }
}