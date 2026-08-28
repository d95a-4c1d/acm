#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for(int i = r, i##e = l; i >= i##e; --i)
#define getlen(x) (x->r-x->l+1)
const int INF = 0x3f3f3f3f;
const int MAXN = 2e6+5;
using namespace std;
namespace FR
{
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    const int SIZE = 1<<20;
    char buf[SIZE], *p1=buf, *p2=buf;
    long long rd(void)
    {
        long long x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = x*10+ch-'0', ch=gc();
        return x;
    }
} using FR::rd;

namespace data
{
    struct nd
    {
        nd *ls, *rs;
        int l, r;
        int len, orz;
        nd *build(void);
        void pull(void);
        int que(int,int);
    } pool[4*MAXN];
    nd *newnd(int l, int r)
    {
        static int cnt;
        pool[cnt]={nullptr,nullptr,l,r,0,INF};
        return pool + cnt++;
    }
} using namespace data;

int a[MAXN];


nd *nd::build(void)
{
    if(l==r)return orz=a[l],len=1, this;
    int m=(l+r)/2;
    ls=newnd(l,m)->build();
    rs=newnd(m+1,r)->build();
    pull();
    return this;
}
void nd::pull(void)
{
    if(ls->len==getlen(ls)&&rs->len==getlen(rs)&&ls->orz==rs->orz)len=getlen(this),orz==ls->orz;
}
int nd::que(int ql,int qr)
{
    if(qr<l||r<ql)return 0;
    if(ql<=l&&r<=qr)return len;
    return max(ls->que(ql,qr),rs->que(ql,qr));
}