#include<cstdio>
#include<cstring>
namespace FAST_READ{
	const int MAX_BUF=1<<20;
	char buf[MAX_BUF+10],*p1=buf,*p2=buf;
	#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,MAX_BUF,stdin),p1==p2)?EOF:*p1++)
	int read(){
		int x=0;char ch=gc();
		while(ch<'0'||ch>'9')ch=gc();
		while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=gc();
		return x;
	}
}
using FAST_READ::read;

using namespace std;
const int N=1e6+10;
int T,n,m,h[N],tot;
struct edge{
	int v,nxt;
}e[N<<1];
void add(int u,int v){
	e[++tot]=(edge){v,h[u]};
	h[u]=tot;
}

bool chk[N];
int bel[N],col[N];
void dfs(int u,int rt,int c){
	bel[u]=rt;col[u]=c;
	for(int i=h[u];i;i=e[i].nxt){
		int v=e[i].v;
		if(col[v]==-1){
			dfs(v,rt,c^1);
		}else{
			if(col[v]==col[u])chk[rt]=true;
		}
	}
}

int main(){
	freopen("teleport.in","r",stdin);
	freopen("teleport.out","w",stdout);
	T=read();n=read();m=read();
	for(int i=1;i<=m;i++){
		int u=read();int v=read();
		add(u,v);add(v,u);
	}
	
	memset(col,-1,sizeof(col));
	for(int i=1;i<=n;i++){
		if(!bel[i]){
			dfs(i,i,0);
		}
	}
	
	int q=read();
	while(q--){
		int s=read();int t=read();
		if(bel[s]!=bel[t])putchar('-'),putchar('1');
		else if(s==t)putchar('0');
		else if(chk[bel[s]]||col[s]!=col[t])putchar('1');
		else putchar('2');
		putchar('\n');
	}
}