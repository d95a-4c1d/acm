#include <cstdio>
#include <cctype>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
#define drep(i, r, l) for(int i = r, i##e = l; i >= i##e; --i)
const int INF = 0x3f3f3f3f;
const int MAXN = 5e5 + 5;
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
        long long tag, minn;
        nd *build(void);
        void pull(void);
        void push(void);
        long long que(int,int);
        void mdfy(int,int,int);
    } pool[16*MAXN];
    nd *newnd(int l, int r)
    {
        static int cnt;
        pool[cnt]={nullptr,nullptr,l,r,0,INF};
        return pool + cnt++;
    }
} using namespace data;

long long n, a[MAXN], b[MAXN], sb[MAXN], c[MAXN], q, m, que[MAXN];

int main(void)
{
    n=rd();
    rep(i,1,n)a[i]=rd();
    rep(i,1,n)b[i]=rd();
    drep(i,n,1)sb[i]=sb[i+1]+b[i];
    rep(i,1,n)c[i]=rd();
    q=rd();
    nd*tree=newnd(0,n)->build();
    while(q--)
    {
        m=rd();
        rep(i,1,m)que[i]=rd();
        rep(i,1,m)
            tree->mdfy(que[i],n,c[que[i]]),
            tree->mdfy(0,que[i]-1,-b[que[i]]);
        printf("%lld\n",tree->que(0,n));
        rep(i,1,m)
            tree->mdfy(que[i],n,-c[que[i]]),
            tree->mdfy(0,que[i]-1,b[que[i]]);
    }
    return 0;
}


nd *nd::build(void)
{
    if(l==r)return minn=sb[l+1]+a[l],this;
    int m=(l+r)/2;
    ls=newnd(l,m)->build();
    rs=newnd(m+1,r)->build();
    pull();
    return this;
}
void nd::pull(void)
{
    minn=min(ls->minn,rs->minn);
}
void nd::push(void)
{
    if(!tag||l==r)return;
    ls->tag+=tag,rs->tag+=tag;
    ls->minn+=tag,rs->minn+=tag;
    tag=0;
}
long long nd::que(int ql,int qr)
{
    if(qr<l||r<ql)return 0;
    if(ql<=l&&r<=qr)return minn;
    return push(),min(ls->que(ql,qr),rs->que(ql,qr));
}
void nd::mdfy(int ql,int qr,int k)
{
    if(qr<l||r<ql)return;
    if(ql<=l&&r<=qr)return minn+=k,tag+=k,void();
    push(),ls->mdfy(ql,qr,k),rs->mdfy(ql,qr,k),pull();
}