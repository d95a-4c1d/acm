#include <iostream>
#include <algorithm>
#include <vector>
#include <forward_list>
#include <array>
#define rep(i, l, r) for(int i = l, i##end = r; i < i##end; ++i)
using namespace std;
const int MAXN = 205;
const int INF = 0x3f3f3f3f;
struct Que{int x, y, t, id;};
int N, M, Q, x, y, w, ti, curr;
int t[MAXN], ans[MAXN], dis[MAXN][MAXN];
int n(int x){return x == INF ? -1 : x;}
void qmin(int &a, const int b){a = min(a, b);}
void updt(int k)
{rep(i, 0, N) rep(j, 0, N) qmin(dis[i][j], dis[i][k] + dis[k][j]);}
int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    rep(i, 0, (cin >> N >> M, N)) cin >> t[i];
    rep(i, 0, N) rep(j, 0, N) dis[i][j] = INF;
    rep(i, 0, N) dis[i][i] = 0;
    rep(i, 0, M) cin >> x >> y >> w, dis[x][y] = dis[y][x] = w;
    rep(i, 0, (cin >> Q, Q))
    {
        cin >> x >> y >> ti;
        while(t[curr] <= ti && curr < N) updt(curr++);
        if(t[x] <= ti && t[y] <= ti) cout << n(dis[x][y]) << endl;
        else cout << -1 << endl;
    }
    return 0;
}