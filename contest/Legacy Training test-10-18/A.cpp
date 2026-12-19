#include <cstdio>
#include <cctype>
using namespace std;

// namespace FR
// {
//     #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
//     const int SIZE = 1 << 20;
//     char buf[SIZE], *p1 = buf, *p2 = buf;
//     int rd(void)
//     {
//         int x = 0;
//         char ch = gc();
//         while(!isdigit(ch)) ch = gc();
//         while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
//         return x;
//     }
// } using FR::rd;

const int MAXN = 1e5 + 5;
char a[MAXN], stk[MAXN];

int main(void)
{
    freopen("A.in", "r", stdin);
    freopen("A.out", "w", stdout);
    int T;
    scanf("%d", &T);
    while(T--)
    {
        scanf("%s", a);
        char *p = a, *top = stk;
        int fail = 0;
        while(*p != '\0')
        {
            if(*p != ')') *top++ = *p;
            else if(top != stk) --top;
            else ++fail;
            ++p;
        }
        p = stk;
        while(p != top)
        {
            if(*p == '(') ++fail;
            else if(fail > 0) --fail;
            else ++fail;
            ++p;
        }
        printf("%d\n", fail);
    }
    return 0;
}