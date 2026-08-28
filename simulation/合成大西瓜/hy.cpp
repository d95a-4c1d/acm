#include <bits/stdc++.h>
#define mid ((l + r) >> 1)
using namespace std;
const int N = 1e7 + 6;
struct node{
    int ls,rs,sum;
}tree[N << 2];int cnt;

int a[N],r[N],n,m;

int bulid(int l,int r){
    int o = ++cnt;
    if (l == r){
        tree[o].sum = a[l];
        return o;
    }
    tree[o].ls = bulid(l,mid);
    tree[o].rs = bulid(mid + 1,r);
    tree[o].sum = tree[tree[o].ls].sum + tree[tree[o].rs].sum;
    return o;
}

int updata(int o,int l,int r,int x,int c){
    int g = ++cnt;
    if (l == r){
        tree[g].sum = c;
        return g;
    }
    if (x <= mid){
        tree[g].ls = updata(tree[o].ls,l,mid,x,c);
        tree[g].rs = tree[o].rs;
    }else{
        tree[g].rs = updata(tree[o].rs,mid + 1,r,x,c);
        tree[g].ls = tree[o].ls;
    }
    return g;
}

int query(int o,int l,int r,int x){
    if (l == r){
        return tree[o].sum;
    }
    if (x <= mid) return query(tree[o].ls,l,mid,x);
    else return query(tree[o].rs,mid + 1,r,x);
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin >> n >> m;
    for (int i = 1; i <= n; ++i){
        cin >> a[i];
    }
    r[0] = bulid(1,n);
    for (int i = 1; i <= m; ++i){
        int v,opt,p;
        cin >> v >> opt >> p;
        if (opt & 1 == 1){
            int c;
            cin >> c;
            r[i] = updata(r[v],1,n,p,c);
        }else{
            cout << query(r[v],1,n,p) << '\n';
            r[i] = r[i - 1];
        }
    }
    return 0;
}