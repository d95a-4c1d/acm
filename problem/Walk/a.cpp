#include <cstdio>
#include <cctype>
#include <vector>
#include <numeric>
#define rep(i, l, r) for(int i = l, i##e =  r; i < i##e; ++i)
using namespace std;
typedef long long ll;

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    template<typename T>
    void rd(T &x)
    {
        x = 0;
        int ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = (T)10 * x + ch - '0', ch = gc();
    }
} using FR::rd;

const ll P = 1e9 + 7;

struct num
{
    ll x;
    num(ll X) : x(X) {}
    #define achive(op) num operator op (const num &a) const { return num{(x op a.x) % P};}
    achive(+) achive(-) achive(*) achive(/)
    num operator = (ll a) {return x = a, *this;}
};


struct mat
{
    int sz;
    vector<vector<num>> v;
    mat(int size, num val = {0}) : sz(size), v(size, vector<num>(size, val)){}
    mat operator * (const mat &x) const
    {
        mat res(sz);
        rep (i, 0, sz) rep (k, 0, sz)
        {
            num tmp = v[i][k];
            rep (j, 0, sz)
                res.v[i][j] = res.v[i][j] + tmp * x.v[k][j];
        }
        return res;
    }
    mat operator ^ (ll k) const
    {
        mat tmp(*this), res(sz);
        rep(i, 0, sz) res.v[i][i] = {1};
        while(k)
        {
            if(k & 1) res = res * tmp;
            tmp = tmp * tmp, k >>= 1;
        }
        return res;
    }
};

int main(void)
{
    ll n, k;
    rd(n), rd(k);
    mat in(n);
    rep(i, 0, n) rep(j, 0, n) rd(in.v[i][j]);
    const mat out = in ^ k;
    num ans = 0;
    for(auto v : out.v) for(auto j : v)  ans = ans + j;
    return printf("%lld\n", ans.x), 0;
}