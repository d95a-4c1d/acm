// #pragma GCC optimize(3)
// #pragma GCC target("avx")
// #pragma GCC optimize("Ofast")
// #pragma GCC optimize("inline")
// #pragma GCC optimize("-fgcse")
// #pragma GCC optimize("-fgcse-lm")
// #pragma GCC optimize("-fipa-sra")
// #pragma GCC optimize("-ftree-pre")
// #pragma GCC optimize("-ftree-vrp")
// #pragma GCC optimize("-fpeephole2")
// #pragma GCC optimize("-ffast-math")
// #pragma GCC optimize("-fsched-spec")
// #pragma GCC optimize("unroll-loops")
// #pragma GCC optimize("-falign-jumps")
// #pragma GCC optimize("-falign-loops")
// #pragma GCC optimize("-falign-labels")
// #pragma GCC optimize("-fdevirtualize")
// #pragma GCC optimize("-fcaller-saves")
// #pragma GCC optimize("-fcrossjumping")
// #pragma GCC optimize("-fthread-jumps")
// #pragma GCC optimize("-funroll-loops")
// #pragma GCC optimize("-fwhole-program")
// #pragma GCC optimize("-freorder-blocks")
// #pragma GCC optimize("-fschedule-insns")
// #pragma GCC optimize("inline-functions")
// #pragma GCC optimize("-ftree-tail-merge")
// #pragma GCC optimize("-fschedule-insns2")
// #pragma GCC optimize("-fstrict-aliasing")
// #pragma GCC optimize("-fstrict-overflow")
// #pragma GCC optimize("-falign-functions")
// #pragma GCC optimize("-fcse-skip-blocks")
// #pragma GCC optimize("-fcse-follow-jumps")
// #pragma GCC optimize("-fsched-interblock")
// #pragma GCC optimize("-fpartial-inlining")
// #pragma GCC optimize("no-stack-protector")
// #pragma GCC optimize("-freorder-functions")
// #pragma GCC optimize("-findirect-inlining")
// #pragma GCC optimize("-fhoist-adjacent-loads")
// #pragma GCC optimize("-frerun-cse-after-loop")
// #pragma GCC optimize("inline-small-functions")
// #pragma GCC optimize("-finline-small-functions")
// #pragma GCC optimize("-ftree-switch-conversion")
// #pragma GCC optimize("-foptimize-sibling-calls")
// #pragma GCC optimize("-fexpensive-optimizations")
// #pragma GCC optimize("-funsafe-loop-optimizations")
// #pragma GCC optimize("inline-functions-called-once")
// #pragma GCC optimize("-fdelete-null-pointer-checks")
// #pragma GCC optimize(2)
#include<bits/stdc++.h>
using namespace std;
const int maxn=101;
int n,m,xs,ys,xt,yt,xb,yb;
char a[maxn][maxn];
int vis[maxn][maxn][maxn][maxn];
bool use[maxn][maxn];
void dfs(int x,int y){
	if(x>2&&a[x-1][y]=='w'&&a[x-2][y]=='w'&&!use[x-1][y]){
		use[x-1][y]=1;
		dfs(x-1,y);
	}
	if(x<n-1&&a[x+1][y]=='w'&&a[x+2][y]=='w'&&!use[x+1][y]){
		use[x+1][y]=1;
		dfs(x+1,y);
	}
	if(y>2&&a[x][y-1]=='w'&&a[x][y-2]=='w'&&!use[x][y-1]){
		use[x][y-1]=1;
		dfs(x,y-1);
	}
	if(y<m-1&&a[x][y+1]=='w'&&a[x][y+2]=='w'&&!use[x][y+1]){
		use[x][y+1]=1;
		dfs(x,y+1);
	}
}
struct pr{
	int x1,y1,x2,y2;
};
// struct que{
// 	vector<pr>qq;
// 	vector<pr>::iterator l, r;
// 	void clear(){
// 		l = qq.begin(), r = l;
// 	}
// 	void push(const pr &x){
// 		if(r != qq.end()) *r++=x;
// 		else qq.push_back(x), ++r;
// 	}
// 	void pop(){
// 		++l;
// 	}
// 	pr front(){
// 		return *l;
// 	}
// 	int size(){
// 		if(l == qq.end()) return 0;
// 		return r - l;
// 	}
// }q[2];
queue<pr> q[2];
void push0(int x1,int y1,int x2,int y2){
	q[0].push({x1,y1,x2,y2});
	
}
void push1(int x1,int y1,int x2,int y2){
	q[1].push({x1,y1,x2,y2});
}
void bfs(){
	queue<pr> empty0, empty1;
	q[0].swap(empty0);
	q[1].swap(empty1);
	push1(xs,ys,xb,yb);
	vis[xs][ys][xb][yb]=1;
	int tag1=0,tag2=0,tag3=0,tag4=0;
	while(q[0].size()||q[1].size()){
		int nowx,nowy,nowbx,nowby;
		if(q[0].size())nowx=q[0].front().x1,nowy=q[0].front().y1,nowbx=q[0].front().x2,nowby=q[0].front().y2,q[0].pop();
		else nowx=q[1].front().x1,nowy=q[1].front().y1,nowbx=q[1].front().x2,nowby=q[1].front().y2,q[1].pop(),tag1=tag2=tag3=tag4=0;
		if(!use[nowbx][nowby])continue;
		if(a[nowbx+1][nowby]!='w')tag1=1;
		if(a[nowbx-1][nowby]!='w')tag2=1;
		if(a[nowbx][nowby+1]!='w')tag3=1;
		if(a[nowbx][nowby-1]!='w')tag4=1;
		if(nowx!=1&&a[nowx-1][nowy]=='w'&&(nowbx!=nowx-1||nowby!=nowy)&&!vis[nowx-1][nowy][nowbx][nowby]){
			vis[nowx-1][nowy][nowbx][nowby]=vis[nowx][nowy][nowbx][nowby];
			push0(nowx-1,nowy,nowbx,nowby);
		}
		if(nowx!=n&&a[nowx+1][nowy]=='w'&&(nowbx!=nowx+1||nowby!=nowy)&&!vis[nowx+1][nowy][nowbx][nowby]){
			vis[nowx+1][nowy][nowbx][nowby]=vis[nowx][nowy][nowbx][nowby];
			push0(nowx+1,nowy,nowbx,nowby);
		}
		if(nowy!=1&&a[nowx][nowy-1]=='w'&&(nowby!=nowy-1||nowbx!=nowx)&&!vis[nowx][nowy-1][nowbx][nowby]){
			vis[nowx][nowy-1][nowbx][nowby]=vis[nowx][nowy][nowbx][nowby];
			push0(nowx,nowy-1,nowbx,nowby);
		}
		if(nowy!=m&&a[nowx][nowy+1]=='w'&&(nowby!=nowy+1||nowbx!=nowx)&&!vis[nowx][nowy+1][nowbx][nowby]){
			vis[nowx][nowy+1][nowbx][nowby]=vis[nowx][nowy][nowbx][nowby];
			push0(nowx,nowy+1,nowbx,nowby);
		}
		if(nowx!=2&&nowbx==nowx-1&&nowby==nowy&&a[nowx-2][nowy]=='w'&&!vis[nowx-1][nowy][nowbx-1][nowby]){
			vis[nowx-1][nowy][nowbx-1][nowby]=vis[nowx][nowy][nowbx][nowby]+1;
			push1(nowx-1,nowy,nowbx-1,nowby);
			tag1=1;
			if(nowbx-1==xt&&nowby==yt)return;
		}
		if(nowx!=n-1&&nowbx==nowx+1&&nowby==nowy&&a[nowx+2][nowy]=='w'&&!vis[nowx+1][nowy][nowbx+1][nowby]){
			vis[nowx+1][nowy][nowbx+1][nowby]=vis[nowx][nowy][nowbx][nowby]+1;
			push1(nowx+1,nowy,nowbx+1,nowby);
			tag2=1;
			if(nowbx+1==xt&&nowby==yt)return;
		}
		if(nowy!=2&&nowbx==nowx&&nowby==nowy-1&&a[nowx][nowy-2]=='w'&&!vis[nowx][nowy-1][nowbx][nowby-1]){
			vis[nowx][nowy-1][nowbx][nowby-1]=vis[nowx][nowy][nowbx][nowby]+1;
			push1(nowx,nowy-1,nowbx,nowby-1);
			tag3=1;
			if(nowbx==xt&&nowby-1==yt)return;
		}
		if(nowy!=m-1&&nowbx==nowx&&nowby==nowy+1&&a[nowx][nowy+2]=='w'&&!vis[nowx][nowy+1][nowbx][nowby+1]){
			vis[nowx][nowy+1][nowbx][nowby+1]=vis[nowx][nowy][nowbx][nowby]+1;
			push1(nowx,nowy+1,nowbx,nowby+1);
			tag4=1;
			if(nowbx==xt&&nowby+1==yt)return;
		}
		if(tag1&&tag2&&tag3&&tag4){
			queue<pr> empty;
			q[0].swap(empty);
		}
	}
}
signed main(){
//	freopen("1.in","r",stdin);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int cnt=0;
	int T;
	cin>>T;
	string s;
	while(T--){
		cin>>n>>m;
		memset(vis,0,sizeof vis);
		for(int i=1;i<=n;i++){
			cin>>s;
			for(int j=1;j<=m;j++){
				a[i][j]=s[j-1];
				if(a[i][j]=='S')a[i][j]='#';
				else if(a[i][j]=='M')xs=i,ys=j,a[i][j]='w';
				else if(a[i][j]=='P')xb=i,yb=j,a[i][j]='w';
				else if(a[i][j]=='K')xt=i,yt=j,a[i][j]='w';
			}
		}
		memset(use,0,sizeof use);
		use[xt][yt]=1;
		dfs(xt,yt);
		bfs();
		int d=0;
		if(vis[xt-1][yt][xt][yt]){
			cout<<vis[xt-1][yt][xt][yt]-1<<'\n';
		}else if(vis[xt+1][yt][xt][yt]){
			cout<<vis[xt+1][yt][xt][yt]-1<<'\n';
		}else if(vis[xt][yt-1][xt][yt]){
			cout<<vis[xt][yt-1][xt][yt]-1<<'\n';
		}else if(vis[xt][yt+1][xt][yt]){
			cout<<vis[xt][yt+1][xt][yt]-1<<'\n';
		}else{
			cout<<"NO"<<'\n';
		}
	}
	return 0;
}