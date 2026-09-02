#include <iostream>
#include <functional>
#include <algorithm>
#define rep(i, l, r) for(int i=l,i##end=r;i<=i##end;++i)
using namespace std;

const int MAXN = 1e5 + 5;
struct vec {
    int x, y, z;
    char mark;
} que[MAXN];

int ans[MAXN];

template<typename T>
void cdq(T *begin, T *end) {
    if(begin + 1 == end) return;
    T *mid = next(begin, distance(begin, end) / 2);
    cdq(begin, mid), cdq(mid, end);
    // sort(begin, end, [](const T &a, const T &b) {return a.x < b.x;});
    for(T *p = begin; p != mid; ++p) p->mark = 'L';
    for(T *p = mid; p != end; ++p) p->mark = 'R';
    sort(begin, end, [](const T &a, const T &b) {return a.y > b.y;});
    function<void(T*, T*)> cdq2 = [&cdq2](T *begin, T *end) {
        if(begin + 1 == end) return;
        T *mid = next(begin, distance(begin, end) / 2);
        cdq2(begin, mid), cdq2(mid, end);
        int cnt = 0;
        auto l = begin, r = mid;
        for(; r != end; ++r) {
            while(l != mid && l->z > r->z) cnt += l->mark == 'L', ++l;
            ans[r->z] += (r->mark == 'R') * cnt;
        }
        inplace_merge(begin, mid, end, [](const T &a, const T &b) {return a.z > b.z;});
    };
    cdq2(begin, end);
}

int n, m, k, pos[MAXN];
int main(void) {
    rep(i, 1, (cin >> n >> m, n)) cin >> que[i].y, que[i].x = i, pos[que[i].y] = i;
    rep(i, 1, n) que[i].z = n + 1;
    rep(i, 1, m) cin >> k, que[pos[k]].z = i;
    cdq(que + 1, que + n + 1);
    rep(i, 1, m) cout << ans[i] << endl;
    return 0;
}