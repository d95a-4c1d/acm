#include<bits/stdc++.h>
#define mid ((l+r)>>1)
#define ls (o<<1)
#define rs (ls|1)
#define id(o) tr[o].id
#define k(o) tr[o].k
#define b(o) tr[o].b
#define y1 yl
#define y0 yO
using namespace std;
const int maxn=2e5+5;
const int N=39989;
const int mody=1e9;
const double esp=1e-5;
int n,op,lstans,cntid,x0,y0,x1,y1,k;
struct segment_tree{
	int id;
	double k,b;
}tr[N*8+11451];

double hight(int x,double k,double b){
	return k*x+b;
}
void update(int o,int l,int r,int x,int y,double k,double b,int id){
	if(
        (hight(l,k(o),b(o))-hight(l,k,b)>=esp||
        (abs(hight(l,k(o),b(o))-hight(l,k,b))<=esp&&id>id(o))&&(hight(r,k(o),b(o))-hight(r,k,b)>=esp||
        abs(hight(r,k(o),b(o))-hight(r,k,b))<=esp&&id>id(o)))
    )return;
	if(x<=l&&r<=y){
		if(
            (hight(l,k,b)-hight(l,k(o),b(o))>=esp||
            abs(hight(l,k,b)-hight(l,k(o),b(o)))<=esp&&id<id(o))&&
            (hight(r,k,b)-hight(r,k(o),b(o))>=esp||
            abs(hight(r,k,b)-hight(r,k(o),b(o)))<=esp&&id<id(o))
        ){
			k(o)=k;b(o)=b;id(o)=id;
			return;
		}
		if(hight(l,k,b)-hight(l,k(o),b(o))>=esp||
            (abs(hight(l,k,b)-hight(l,k(o),b(o)))<=esp&&id<id(o))){
			int l1=l,r1=r-1;
			while(l1<r1){
				int mid1=(l1+r1+1)>>1;
				if(hight(mid1,k,b)-hight(mid1,k(o),b(o))>=esp||abs(hight(mid1,k,b)-hight(mid1,k(o),b(o)))<=esp&&id<id(o))r1=mid1-1;
				else l1=mid1;
			}
			if(l1>=mid){
				update(rs,mid+1,r,l1+1,r,k(o),b(o),id(o));
				k(o)=k;b(o)=b;id(o)=id;
				return;
			}else{
				update(ls,l,mid,l,l1,k,b,id);
				return;
			}
		}else{
			int l1=l+1,r1=r;
			while(l1<r1){
				int mid1=(l1+r1+1)>>1;
				if(hight(mid1,k,b)-hight(mid1,k(o),b(o))>=esp||abs(hight(mid1,k,b)-hight(mid1,k(o),b(o)))<=esp&&id>id(o))l1=mid1;
				else r1=mid1-1;
			}
			if(l1<=mid+1){
				update(ls,l,mid,l,l1-1,k(o),b(o),id(o));
				k(o)=k;b(o)=b;id(o)=id;
				return;
			}else{
				update(rs,mid+1,r,l1,r,k,b,id);
				return;
			}
		}
	}
	if(x<=mid)update(ls,l,mid,x,y,k,b,id);
	if(y>mid)update(rs,mid+1,r,x,y,k,b,id);
	return;
}
struct ans{
	double max;
	int mxid;
};
ans max(ans x,ans y){
	if(abs(x.max-y.max)<=esp){
		if(x.mxid<y.mxid)return x;
		return y;
	}
	if(x.max-y.max>=esp)return x;
	return y;
}
ans query(int o,int l,int r,int x){
	if(l==r)return {hight(x,k(o),b(o)),id(o)};
	if(x<=mid)return max((ans){hight(x,k(o),b(o)),id(o)},query(ls,l,mid,x));
	return max((ans){hight(x,k(o),b(o)),id(o)},query(rs,mid+1,r,x));
}

signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n;
	while(n--){
		cin>>op;
		if(op){
			cin>>x0>>y0>>x1>>y1;
			x0=(x0+lstans-1)%N+1;
			x1=(x1+lstans-1)%N+1;
			y0=(y0+lstans-1)%mody+1;
			y1=(y1+lstans-1)%mody+1;
			if(x0>x1)swap(x0,x1),swap(y0,y1);
			if(x0==x1)update(1,1,N,x0,x1,0,max(y0,y1),++cntid);
			else update(1,1,N,x0,x1,double(y1-y0)/double(x1-x0),y0-double(y1-y0)*x0/(x1-x0),++cntid);
		}else{
			cin>>k;
			k=(k+lstans-1)%N+1;
			lstans=query(1,1,N,k).mxid;
			cout<<lstans<<'\n';
		}
	}
	return 0;
}