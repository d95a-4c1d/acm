#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
const int maxn=1e5+5;
template<class T>inline void read(T &x){
	x^=x;static signed c,f;c^=c,f^=f;
	do if(c==45)f=1;while(c=getchar(),c<48||c>57);
	do x=(x<<1)+(x<<3)+(c^48);while(c=getchar(),c>=48&&c<=57);
	if(f)--x^=-1;
}
template<class T>inline void write(T x) {
	static signed buf[40],*p=buf;
	if(x<0)--x^=-1,putchar(45);
	do *++p=(x%10)^48;while(x/=10);
	do putchar(*p);while(--p-buf);
}
int n,m,h[maxn],cnt,l=1e9,r,t,w[maxn],son[maxn],root;
long long f[maxn],sum[maxn];
bool flag=1,flag2=1;
multiset<long long>a[maxn];
vector<long long>a2[maxn];
struct{
	int to,nxt,w;
}e[maxn];
void add(int x,int y,int z){
	e[++cnt]={y,h[x],z};
	h[x]=cnt;
}
int mx[maxn],sc[maxn];
void dfs00(int x,int y){
	for(int i=h[x];i;i=e[i].nxt){
		if(e[i].to==y)continue;
		int t=e[i].to;
		dfs00(t,x);
		if(mx[t]+e[i].w>mx[x])sc[x]=mx[x],mx[x]=mx[t]+e[i].w;
		else if(mx[t]+e[i].w>sc[x])sc[x]=mx[t]+e[i].w;
	}
	r=max(r,mx[x]+sc[x]);
}
void dfs0(int x,int y){
	if(e[h[x]].to==y)h[x]=e[h[x]].nxt;
	for(int i=h[x];i;i=e[i].nxt){
		if(e[e[i].nxt].to==y)e[i].nxt=e[e[i].nxt].nxt;
		int t=e[i].to;
		son[x]++;
		dfs0(t,x);
		if(mx[t]+e[i].w>mx[x])sc[x]=mx[x],mx[x]=mx[t]+e[i].w;
		else if(mx[t]+e[i].w>sc[x])sc[x]=mx[t]+e[i].w;
	}
	r=max(r,mx[x]+sc[x]);
}
int sta[maxn],top,tag[maxn];
void dfs(int x,int k){
	for(int i=h[x];i;i=e[i].nxt)dfs(e[i].to,k);
	top=0;
    for(int i=h[x];i;i=e[i].nxt){
    	if(f[e[i].to]+e[i].w>=k)t++;
    	else sta[++top]=f[e[i].to]+e[i].w;
	}
    sort(sta+1,sta+top+1);
    for(int i=1;i<=top;i++)if(tag[i]!=x){
        int l=i+1,r=top;
        while(l<r){
            int mid=(l+r)/2;
            if(sta[i]+sta[mid]>=k)r=mid;
            else l=mid+1;
        }
        while(tag[l]==x&&l<=top)l++;
        if(l<=top)tag[i]=tag[l]=x,t++;
        while(tag[top]==x)top--;
    }
    for(int i=top;i>=1;i--)
        if(tag[i]!=x){
            f[x]=sta[i];
            break;
        }
}
bool check(int k){
	t=0;
	memset(tag,0,sizeof tag);
	memset(f,0,sizeof f);
	dfs(root,k);
	return t>=m;
}
bool check2(int k){
	int now=1,c=0;
	for(int i=2;i<=n;i++){
		if(sum[i]-sum[now]>=k){
			c++;
			now=i;
			if(c>=m)return 1;
		}
	}
	return 0;
} 
signed main(){
	read(n);read(m);
	for(int i=1,x,y,z;i<n;i++){
		read(x);read(y);read(z);
		flag&=x==1;
		flag2&=y==x+1;
		w[y]=z;
		add(x,y,z);add(y,x,z);
		l=min(l,z);
	}
	if(m==1){
		dfs00(1,0);
		write(r);
		return 0;
	}else if(flag){
		sort(w+2,w+1+n);
		int ans=1e9;
		for(int i=n;i>=n-m+1;i--)ans=min(ans,w[i]+w[2*n-i+1-2*m]);
		write(ans);
		return 0;
	}else if(flag2){
		int l=1,r=250000000;
		for(int i=2;i<=n;i++)sum[i]=sum[i-1]+w[i];
		while(l<r){
			int mid=(l+r+1)>>1;
			if(check2(mid))l=mid;
			else r=mid-1;
		}
		write(l);
		return 0;
	}
//	dfs000(1,0);
	root=1;
	dfs0(root,0);
	while(l<r){
		int mid=(l+r+1)/2;
		if(check(mid))l=mid;
		else r=mid-1;
	}
	write(r);
	return 0;
}