#include <iostream>
#include <vector>
using namespace std;
int read(){
	int re=0,c=getchar();
	while(c<'0'||c>'9') c=getchar();
	while(c>='0'&&c<='9') re=(re<<3)+(re<<1)+(c^48),c=getchar();
	return re;
}
const int maxn=3005;
int n,m,h,r[maxn],l[maxn],nv[maxn];
int v[maxn][maxn],nx[maxn][maxn],ans;
void init()
{
	ans=0;
	for (int i=1;i<=m;i++) l[i]=r[i]=v[i][n+1]=0;
}
void solve()
{
	n=read(),m=read(),h=read();
	init();
	for (int i=1;i<=m;i++)
	{
		int k=read(),tr=0;
		for (int j=1;j<=k;j++)
		{
			int tc=read(),tv=read();
			for (int t=tr+1;t<=tr+tc;t++) v[i][t]=tv;
			tr+=tc;
		}
		for (int j=n;j;j--) nx[i][j]=v[i][j]==v[i][j+1]?nx[i][j+1]:j;
	}
	for (int i=1;i<=n;i++) nv[i]=read();
	for (int i=1;i<=n;i++)
	{
		for (int j=1;j<=m;j++)
		{
			r[j]++;
			if(r[j]-l[j]>h){cout<<ans<<endl;return;}
		}
		int val=nv[i],ma=0,mp=0,ms=0;
		for (int j=1;j<=m;j++)
		{
			if(val!=v[j][l[j]+1]) continue;
			int tc=min(r[j],nx[j][l[j]+1])-l[j];
			if(tc>ma) ma=tc,mp=j,ms=r[j]-l[j];
			else if(tc==ma&&r[j]-l[j]>ms) mp=j,ms=r[j]-l[j];
		}
		if(!mp) continue;
		ans+=ma,l[mp]+=ma;
	}
	cout<<ans<<endl;
}
int main()
{
	int t=read();
	while(t--) solve();
	return 0;
}
