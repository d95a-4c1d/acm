#include<bits/stdc++.h>
#define int long long

using namespace std;

const int N=25;
const int INF=0x3f3f3f3f3f3f3f3f;

int n,m,g[4][2]={0,1,0,-1,
				 1,0,-1,0};
bool vis[N][N][N][N],flag;
char pc[N][N],c[4]={'E','W','S','N'};
int num;

struct state //state:×´Ì¬
{
	int x,y;//ÈËµÄÎ»ÖÃ
	int bx,by;//Ïä×ÓµÄÎ»ÖÃ(b:box)
	string s;//ÓÃÓÚ¼ÇÂ¼×ßµ½µ±Ç°Î»ÖÃµÄ×ß·¨
	int ps,step;//ps(push):ÓÃÓÚ¼ÇÂ¼ÍÆÏä×ÓµÄ´ÎÊý step:¼ÇÂ¼×ßµÄ×Ü´ÎÊý
	
	bool operator <(const state &a)const {
		if(ps==a.ps)return step>a.step;
		return ps>a.ps;
	}
} s;//s¼ÇÂ¼³õÊ¼×´Ì¬

void Input() 
{
	for(int i=1; i<=n; i++) 
	{
		string in;
		cin>>in;
		for(int j=1; j<=m; j++) 
		{
			pc[i][j]=in[j-1];
			if(pc[i][j]=='S')s.x=i,s.y=j;
			else if(pc[i][j]=='B')s.bx=i,s.by=j;
		}
	}
		
}

void Output_Success(state &P)
{
	cout<<"Maze #"<<num<<endl<<P.s<<endl;
	flag=0;
}

void Output_Impossible()
{cout<<"Maze #"<<num<<endl<<"Impossible."<<endl;}

#define mk vis[t.x][t.y][t.bx][t.by]
bool check(state &t,int i) //tÊÇÐèÒªÅÐ¶ÏÄÜ·ñ×ßµÄ×´Ì¬£¬iÊÇÈË×ßµÄ·½Ïò 
{
	if(t.x<1||t.x>n||t.y<1||t.y>m||pc[t.x][t.y]=='#'||mk) return false;//±ß½ç 
	if(t.x==t.bx&&t.y==t.by) //Ïä×Ó 
	{
		int xx=t.bx+g[i][0],yy=t.by+g[i][1];
		if(pc[xx][yy]=='#'||xx<1||xx>n||yy<1||yy>m) return false;
		t.bx=xx,t.by=yy;
		t.ps++;
		t.s+=c[i];
	}
	else t.s+=c[i]-'A'+'a';
	t.step++;
	mk=1;//¶ÔÐÂ×´Ì¬½øÐÐ±ê¼Ç 
	return true;
}
#undef mk

void bfs(state s,int num) 
{
	priority_queue<state> q;
	q.push(s);
	vis[s.x][s.y][s.bx][s.by]=1;
	while(!q.empty()) 
	{
		state t=q.top();
		q.pop();
		for(int i=0; i<4; i++) 
		{
			state P=t;
			P.x=t.x+g[i][0],P.y=t.y+g[i][1];
			if(check(P,i))
			{
				if(pc[P.bx][P.by]=='T') 
				{Output_Success(P);return;}
				q.push(P);
			}	
		}
	}
}

void sov()
{
	num++;
	flag=1;//±ê¼ÇÊÇ·ñÄÜ×ßµ½ 0±íÊ¾×ßµ½ÁË 1±íÊ¾×ß²»µ½ 
	memset(vis,0,sizeof(vis));
	s.s="";s.ps=0;s.step=0;
	Input();
	bfs(s,num);
	if(flag) Output_Impossible();
	cout<<endl;
}

signed main() 
{
	while(cin>>n>>m && n && m) sov();
	return 0;
}