#include <cstdio>
#include <cctype>
#include <vector>
#include <utility>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    long long rd(void)
    {
        long long x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

const int MAXN = 100 + 5;
int n, m;
int mat[MAXN][MAXN];

inline int f(int j) { return m - j + 1;}
inline int g(int i) { return n - i + 1;}

inline pair<bool, int> ok(int i, int j)
{
    int cntf = 0, cnt = 0, type = 0, type2 = 0;
    int tmp = mat[i][j] == j;
    cnt += tmp;
    tmp = mat[i][j] == f(j);
    cnt += tmp, type |= 2;
    tmp = mat[i][f(j)] == j;
    cnt += tmp;
    tmp = mat[i][f(j)] == f(j);
    cnt += tmp, type |= 1;
    tmp = mat[g(i)][j] == j;
    cnt += tmp;
    tmp = mat[g(i)][j] == f(j);
    cnt += tmp, type2 |= 2;
    tmp = mat[g(i)][f(j)] == j;
    cnt += tmp;
    tmp = mat[g(i)][f(j)] == f(j);
    cnt += tmp, type2 |= 1;
    return {cnt == 2 && cntf == 2, type & type2};
}

pair<int, int> option[MAXN*MAXN], *tot = option;
inline void op0(int i)
{
    *++tot = {0, i};
}
inline void op1(int j)
{
    *++tot = {1, j};
}

int main(void)
{
    int n = rd(), m = rd();
    rep(i, 1, n) rep(j, 1, m) mat[i][j] = rd();
    rep(i, 1, n / 2) rep(j, 1, m / 2)
    {
        auto pr = ok(i, j);
        if(pr.first)
        {
            switch (pr.second)
            {
            case 0:
                op1(j), op0(i), op1(j), op0(i);
                break;
            case 1:
                break;
            case 2:
                op0(i), op1(f(j)), op1(j), op0(i);
                break;
            }
        }
        else return printf("NO\n"), 0;
    }
    printf("YES\n%d\n", tot - option);
    for(auto *p = option + 1; p <= tot; ++p)
        printf("%d %d\n", p->first, p->second);
    return 0;
}