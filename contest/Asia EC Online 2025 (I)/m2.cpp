#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define N 5001
struct pp{
	ll t,w,nxt;
	bool fl;
}p[N*30];
ll head[N],cnt;
ll d[N][N];
bool vis[N][N];
	ll n,m;
struct W{
	ll tp,k;
	ll w;
	bool operator< (const W &a)const{
		return w<a.w;
	}
};
void add(ll x,ll y,ll z,bool f){
	p[++cnt].w=z;
	p[cnt].t=y;
	p[cnt].nxt=head[x];
	head[x]=cnt;
	p[cnt].fl=f;
}
queue<ll> q1,q2;
ll ans=n;
void bfs(ll k){
	ll vis[n+2];
	for(ll i=1;i<=n;i++) vis[i]=0;
	while(q2.size()){
		q1.push(q2.front());
		vis[q2.front()]=1;
		q2.pop();
	}
	while(!q1.empty()){
		ll t=q1.front();
		q1.pop();
		vis[t]=0;
		for(ll i=head[t];i;i=p[i].nxt){
			ll to=p[i].t;
			if(p[i].fl==1){
				d[k+1][to]=min(d[k+1][to],d[k][t]);
			}else{
				if(d[k][to]>d[k][t]+p[i].w){
					d[k][to]=d[k][t]+p[i].w;
					if(!vis[to]){
						vis[to]=1;
						q1.push(to);
					}
				}
			}
		}
	}
	for(ll i=1;i<=n;i++){
		if(d[k+1][i]!=(ll)(1e18)) q2.push(i);
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(ll i=1;i<n;i++){
		ll x,y,z;
		cin>>x>>y>>z;
		add(x,y,z,0);
		add(y,x,z,0);
	}
	for(ll i=1;i<=m;i++){
		ll x,y;
		cin>>x>>y;
		add(x,y,0,1);
		add(y,x,0,1);
	}
	for(ll i=0;i<=n;i++){
		for(ll j=1;j<=n;j++){
			d[i][j]=(ll)(1e18);
		}
	}
	d[0][1]=0;
	q2.push(1);
	bool f=0;
	for(ll i=0;i<=n;i++){
		if(f){
			cout<<0<<endl;
			continue;
		}
		bfs(i);
		ll res=0;
		for(ll j=1;j<=n;j++){
			if(i) d[i][j]=min(d[i-1][j],d[i][j]);
			res+=d[i][j];
		}
		if(res==0) f=1;
		cout<<res<<endl;
	}
	return 0;
} 