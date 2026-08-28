#include <cstdio>
#include <cctype>
#include <assert.h>
#include <array>
#include <vector>
#include <algorithm>
#include <tuple>
#define rep(i, l, r) for(int i = l, i##e =  r; i < i##e; ++i)
using namespace std;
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
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
    }
} using FR::rd;

typedef long long ll;
typedef tuple<int, int, int> edge;
#define qmin(a, b) (a = min(a, b))
const ll INF = 0x3f3f3f3f3f3f3f3f;

struct mat
{
    int sz;
    vector<vector<ll>> v;
    mat(int size, ll val = INF) : sz(size), v(size, vector<ll>(size, val)) {}
    mat(int size, const vector<edge> &in) : mat(size)
    {
        for (auto &i : in)
        {
            int x, y, w;
            tie(x, y, w) = i;
            v[x][y] = v[y][x] = w;
        }
    }
    mat operator * (const mat &x) const
    {
        mat res(sz);
        rep (i, 0, sz) rep (k, 0, sz)
        {
            ll tmp = v[i][k];
            rep (j, 0, sz)
                qmin(res.v[i][j], tmp + x.v[k][j]);
        }
        return res;
    }
    mat operator ^ (int k) const
    {
        mat tmp(*this), res(sz);
        rep(i, 0, sz) res.v[i][i] = 0;
        while(k)
        {
            if(k & 1) res = res * tmp;
            tmp = tmp * tmp, k >>= 1;
        }
        return res;
    }
};

int rnk(int x, const vector<int> &tb)
{
    return lower_bound(tb.begin(), tb.end(), x) - tb.begin();
}

int main(void)
{
    int N, T, S, E;
    rd(N), rd(T), rd(S), rd(E);
    vector<int> tb;
    vector<edge> in(T);
    for(auto &i : in)
    {
        int w, u, v;
        rd(w), rd(u), rd(v);
        i = make_tuple(u, v, w);
        tb.push_back(u);
        tb.push_back(v);
    }
    tb.push_back(S), tb.push_back(E);
    sort(tb.begin(), tb.end());
    tb.erase(unique(tb.begin(), tb.end()), tb.end());
    for(auto &i : in)
    {
        int u, v, w;
        tie(u, v, w) = i;
        u = rnk(u, tb), v = rnk(v, tb);
        i = make_tuple(u, v, w);
    }
    int s = rnk(S, tb), t = rnk(E, tb);
    ll ans =
        s == (int)tb.size() || t == (int)tb.size() ?
        INF : (mat(tb.size(), in)^N).v[s][t];
    return printf("%lld\n", ans), 0;
}
// struct num
// {
//     long long x;
//     #define achive(op) num operator + (const num &a) const { return num{(x op a.x) % P}}
// };
