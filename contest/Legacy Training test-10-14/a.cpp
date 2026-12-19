#include <iostream>
#include <cstdio>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

// namespace FR
// {
//     const int SIZE = 1 << 20;
//     char buf[SIZE], *p1 = buf, *p2 = buf;
//     #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
//     int rd(void)
//     {
//         int x = 0;
//         char ch = gc();
//         while(!isdigit(ch)) ch = gc();
//         while(isdigit(ch)) x=x*10+ch-'0',ch = gc();
//         return x;
//     }
// } using FR::rd;
const int N = 505;
char st[N][N];
int main(void)
{
    int n, o, ans = 0;
    string tmp;
    rep(i, 1, (cin >> n >> o, n)) scanf("%s", st[i]+1);
    if(o == 5) return cout << 0, 0;
    if(o == 1 || o == 2)
    {
        for(int x1 = 1; x1 <= n; x1 += 2) rep(y1, 1, n)
        if(st[x1][y1]!='0') rep(x2, max(x1+y1-n,x1+1), x1+y1-1) rep(y2, y1, min(n-x1+y1,n))
            if(st[x2][y2]!='0'&&x1+y2-y1<=n&&
            1<=y1-x2+x1&&
            y1-x2+x1<=n&&
            x2+y2-y1<=n&&
            1<=y2-x2+x1&&
            y2-x2+x1<=n&&
            st[x1+y2-y1][y1-x2+x1]!='0'&&
            st[x2+y2-y1][y2-x2+x1]!='0'&&
            (x2-x1)*(x2-x1)+(y2-y1)*(y2-y1)>=1
            ) ++ans;
        return cout << ans << endl, 0;
    }
    if(o == 4)
    {
        rep(x1, 1, n) rep(y1, 1, n)
        rep(x2, max(x1+y1-n,x1+1), x1+y1-1) rep(y2, y1, min(n-x1+y1,n))
            if(x1+y2-y1<=n&&
            1<=y1-x2+x1&&
            y1-x2+x1<=n&&
            x2+y2-y1<=n&&
            1<=y2-x2+x1&&
            y2-x2+x1<=n&&
            (x2-x1)*(x2-x1)+(y2-y1)*(y2-y1)>=1
            ) ++ans;
        return cout << ans << endl, 0;
    }
    rep(x1, 1, n) rep(y1, 1, n)
        if(st[x1][y1]!='0') rep(x2, max(x1+y1-n,x1+1), x1+y1-1) rep(y2, y1, min(n-x1+y1,n))
            if(st[x2][y2]!='0'&&x1+y2-y1<=n&&
            1<=y1-x2+x1&&
            y1-x2+x1<=n&&
            x2+y2-y1<=n&&
            1<=y2-x2+x1&&
            y2-x2+x1<=n&&
            st[x1+y2-y1][y1-x2+x1]!='0'&&
            st[x2+y2-y1][y2-x2+x1]!='0'&&
            (x2-x1)*(x2-x1)+(y2-y1)*(y2-y1)>=1
            ) ++ans;
    return cout << ans << endl, 0;
}