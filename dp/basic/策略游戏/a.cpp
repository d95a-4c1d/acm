#include <cmath>
#include <climits>
#include <iostream>
#include <algorithm>
using namespace std;
typedef long long ll;
#define rep(i, l, r) for(int i = l, i##end = r; i < i##end; ++i)

const int MAXN = 1e5 + 5;
const int LGMAXN = 20;
const int INF = 0x3f3f3f3f;

struct ST
{
    int tbmax[MAXN][LGMAXN];
    int tbmin[MAXN][LGMAXN];
    int size;

    void build(const int *l, const int *r)
    {
        size = distance(l, r);
        rep(i, 0, size) tbmax[i][0] = tbmin[i][0] = l[i];
        rep(k, 1, LGMAXN)
            rep(i, 0, size)
                if(i + (1<<(k-1)) < size)
                    tbmax[i][k] = max(tbmax[i][k-1], tbmax[i + (1<<(k-1))][k-1]),
                    tbmin[i][k] = min(tbmin[i][k-1], tbmin[i + (1<<(k-1))][k-1]);
                else
                    tbmax[i][k] = tbmax[i][k-1],
                    tbmin[i][k] = tbmin[i][k-1];
    }

    inline int qmax(int l, int r)
    {
        int ql = l - 1, k = (int)log2(r - ql), qr = r - (1 << k);
        return max(tbmax[ql][k], tbmax[qr][k]);
    }

    inline int qmin(int l, int r)
    {
        int ql = l - 1, k = (int)log2(r - ql), qr = r - (1 << k);
        return min(tbmin[ql][k], tbmin[qr][k]);
    }
} st;

struct EXST
{
    int tbpmax[MAXN][LGMAXN];
    int tbpmin[MAXN][LGMAXN];
    int tbnmax[MAXN][LGMAXN];
    int tbnmin[MAXN][LGMAXN];
    int size;

    void build(const int *l, const int *r)
    {
        size = distance(l, r);
        rep(i, 0, size)
            tbpmax[i][0] = -INF,
            tbpmin[i][0] = INF,
            tbnmax[i][0] = -INF,
            tbnmin[i][0] = INF;
        rep(i, 0, size)
            if(l[i] >= 0) tbpmax[i][0] = tbpmin[i][0] = l[i];
            else tbnmax[i][0] = tbnmin[i][0] = l[i];
        rep(k, 1, LGMAXN)
            rep(i, 0, size)
                if(i + (1<<(k-1)) < size)
                    tbpmax[i][k] = max(tbpmax[i][k-1], tbpmax[i + (1<<(k-1))][k-1]),
                    tbpmin[i][k] = min(tbpmin[i][k-1], tbpmin[i + (1<<(k-1))][k-1]),
                    tbnmax[i][k] = max(tbnmax[i][k-1], tbnmax[i + (1<<(k-1))][k-1]),
                    tbnmin[i][k] = min(tbnmin[i][k-1], tbnmin[i + (1<<(k-1))][k-1]);
                else
                    tbpmax[i][k] = tbpmax[i][k-1],
                    tbpmin[i][k] = tbpmin[i][k-1],
                    tbnmax[i][k] = tbnmax[i][k-1],
                    tbnmin[i][k] = tbnmin[i][k-1];
    }

    inline int qpmax(int l, int r)
    {
        int ql = l - 1, k = (int)log2(r - ql), qr = r - (1 << k);
        return max(tbpmax[ql][k], tbpmax[qr][k]);
    }

    inline int qpmin(int l, int r)
    {
        int ql = l - 1, k = (int)log2(r - ql), qr = r - (1 << k);
        return min(tbpmin[ql][k], tbpmin[qr][k]);
    }

    inline int qnmax(int l, int r)
    {
        int ql = l - 1, k = (int)log2(r - ql), qr = r - (1 << k);
        return max(tbnmax[ql][k], tbnmax[qr][k]);
    }

    inline int qnmin(int l, int r)
    {
        int ql = l - 1, k = (int)log2(r - ql), qr = r - (1 << k);
        return min(tbnmin[ql][k], tbnmin[qr][k]);
    }
} exst;

int A[MAXN], B[MAXN];

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    rep(i, 1, n + 1) cin >> A[i];
    rep(i, 1, m + 1) cin >> B[i];
    exst.build(A + 1, A + n + 1);
    st.build(B + 1, B + m + 1);
    rep(i, 0, q)
    {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        ll ans = LLONG_MIN;
        if(exst.qpmax(l1, r1) != -INF) ans = max(ans, 1ll * exst.qpmax(l1, r1) * st.qmin(l2, r2));
        if(exst.qpmin(l1, r1) != INF) ans = max(ans, 1ll * exst.qpmin(l1, r1) * st.qmin(l2, r2));
        if(exst.qnmax(l1, r1) != -INF) ans = max(ans, 1ll * exst.qnmax(l1, r1) * st.qmax(l2, r2));
        if(exst.qnmin(l1, r1) != INF) ans = max(ans, 1ll * exst.qnmin(l1, r1) * st.qmax(l2, r2));
        cout << ans << endl;
    }
    return 0;
}