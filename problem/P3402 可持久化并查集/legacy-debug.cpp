#include<bits/stdc++.h>
#define ls(o) tr[o].ls
#define rs(o) tr[o].rs
#define mid ((l+r)>>1)
using namespace std;
const int maxn=7.5e6+5;
int n,m,root[maxn],i=1,fx,fy;
struct node{
    int ls,rs,f,l;
}tr[maxn];int cnt;
void build(int &o,int l,int r){
    if(!o)o=++cnt;
    if(l==r){
        tr[o].f=l,tr[o].l=1;
        return;
    }
    build(ls(o),l,mid);
    build(rs(o),mid+1,r);
}
int find(int o,int l,int r,int x){
    if(l==r)return o;
    if(x<=mid)return find(ls(o),l,mid,x);
    return find(rs(o),mid+1,r,x);
}
void update(int &o,int lsto,int l,int r,int x,int y){
    if(!o)o=++cnt;
    if(l==r){
        tr[o].f=y,tr[o].l=(tr[fx].l==tr[fy].l)?tr[fx].l+1:max(tr[fx].l,tr[fy].l);
        return;
    }
    if(x<=mid)update(ls(o),ls(lsto),l,mid,x,y),rs(o)=rs(lsto);
    else update(rs(o),rs(lsto),mid+1,r,x,y),ls(o)=ls(lsto);
}
int find(int x){
    int father=find(root[i-1],1,n,x);
    return tr[father].f==x?father:find(tr[father].f);
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>n>>m;
    build(root[0],1,n);
    for(int op,x,y;i<=m;i++){
        cin>>op;
        if(op==1){
            cin>>x>>y;
            fx=find(x),fy=find(y);
            if(fx==fy)root[i]=root[i-1];
            else if(tr[fx].l<tr[fy].l)update(root[i],root[i-1],1,n,tr[fx].f,tr[fy].f);
            else update(root[i],root[i-1],1,n,tr[fy].f,tr[fx].f);
        }else if(op==2){
            cin>>x;
            root[i]=root[x];
        }else{
            root[i]=root[i-1];
            cin>>x>>y;
            cout<<(find(x)==find(y))<<'\n';
        }
    }
    
    return 0;
}