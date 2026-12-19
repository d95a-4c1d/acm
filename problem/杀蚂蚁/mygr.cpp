#include<bits/stdc++.h>
#define int long long
#define float double 
using namespace std;
int n,m,s,d,r,t,times;
const float eps=1e-9;
int tx[6]={0,1,0,-1,0},ty[6]={0,0,1,0,-1};
int inf=0x7fffffff;

bool cake=true;

float power[(int)2e5+5];

struct area{
	int cnt;
	bool move;
}Map[15][15];
int cnt=0,tot=0;
struct enemy{
	int age,hp,level,x,y,toward,lx,ly;
	bool take,undeath;
}ant[15];
bool cmp(enemy a,enemy b)
{
	return a.age>b.age;
}
struct Sentry{
	int r,dam,x,y;
}sen[25];
struct Vector2{
	float x,y;
	Vector2()
	{
		x=0;
		y=0;
	}
	Vector2(int x1,int y1)
	{
		x=x1;
		y=y1;
	}
	Vector2(float x1,float y1)
	{
		x=x1;
		y=y1;
	}
};
float getdis(Vector2 a,Vector2 b)
{
	float dis;
	dis=sqrt((a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y));
	return dis;
}
void gameover(bool take)
{
	if(take)
	{
		printf("Game over after %lld seconds\n",times);
		sort(ant+1,ant+1+6,cmp);
		printf("%lld\n",cnt);
		for(int i=1;i<=6;i++)
		{
			
			if(ant[i].undeath)
			{
				printf("%lld %lld %lld %lld %lld\n",ant[i].age,ant[i].level,ant[i].hp,ant[i].y-1,ant[i].x-1);
			}
		}
		times=inf;
	}
	else
	{
		printf("The game is going on\n");
		sort(ant+1,ant+1+6,cmp);
		printf("%lld\n",cnt);
		for(int i=1;i<=6;i++)
		{
			
			if(ant[i].undeath)
			{
				printf("%lld %lld %lld %lld %lld\n",ant[i].age,ant[i].level,ant[i].hp,ant[i].y-1,ant[i].x-1);
			}
		}
	}
}
void init()
{
	power[1]=1.1f;
	for(int i=2;i<=(int)2e5;i++)
		power[i]=power[i-1]*1.1f;
	scanf("%lld%lld%lld%lld%lld",&n,&m,&s,&d,&r);
	n++;m++;
	for(int i=0;i<=m+1;i++)
		Map[i][0].move=Map[i][n+1].move=true;
	for(int i=0;i<=n+1;i++)
		Map[0][i].move=Map[m+1][i].move=true;
	for(int i=1;i<=s;i++)
	{
		scanf("%lld%lld",&sen[i].y,&sen[i].x);
		sen[i].x++;sen[i].y++;
		Map[sen[i].x][sen[i].y].move=true;
	}
	scanf("%lld",&t);
}
void respawn()
{
	if(cnt<6  and !Map[1][1].move)
	{
		cnt++;
		tot++;
		for(int i=1;i<=6;i++)
		{
			if(!ant[i].undeath)
			{
				ant[i].undeath=true;
				ant[i].take=false;
				ant[i].x=ant[i].y=1;
				ant[i].age=0;
				ant[i].level=(tot-1)/6+1;
				ant[i].hp=4*pow(1.1f,ant[i].level);
				ant[i].toward=1;
				ant[i].lx=1;
				ant[i].ly=1;
				Map[1][1].move=true;
				break;
			}
		}
	}
}
void updateMap()
{
	
	for(int i=1;i<=6;i++)
		if(ant[i].undeath)
		{
			if(ant[i].take)
				Map[ant[i].x][ant[i].y].cnt+=5;
			else
				Map[ant[i].x][ant[i].y].cnt+=2;
		}
}
void move()
{
	sort(ant+1,ant+1+6,cmp);
	for(int i=1;i<=6;i++)
	{
		if(!ant[i].undeath)
			continue;
		int Max=-1,to=-1;
		for(int j=1;j<=4;j++)
			if(!Map[ant[i].x+tx[j]][ant[i].y+ty[j]].move  and (ant[i].x+tx[j]!=ant[i].lx or ant[i].y+ty[j]!=ant[i].ly))
			{
				if(Map[ant[i].x+tx[j]][ant[i].y+ty[j]].cnt>Max)
				{
					Max=Map[ant[i].x+tx[j]][ant[i].y+ty[j]].cnt;
					to=j;
				}
			}
		
		if(to==-1)
		{
			ant[i].lx=ant[i].x;
			ant[i].ly=ant[i].y;
			if(ant[i].x==m and ant[i].y==n and cake)
			{
				cake=false;
				ant[i].take=true;
				ant[i].hp=min(ant[i].hp+(int)2*power[ant[i].level],(int)4*power[ant[i].level]);
			}
			continue;
		}
		
		if((ant[i].age+1)%5==0)
		{
			if(to==1)to=4;
			else to-=1;
			while(Map[ant[i].x+tx[to]][ant[i].y+ty[to]].move  or (ant[i].x+tx[to]==ant[i].lx and ant[i].y+ty[to]==ant[i].ly))
			{
				if(to==1)to=4;
				else to-=1;
			}
		}
		ant[i].lx=ant[i].x;
		ant[i].ly=ant[i].y;
		Map[ant[i].x][ant[i].y].move=false;
		ant[i].x+=tx[to];
		ant[i].y+=ty[to];
		Map[ant[i].x][ant[i].y].move=true;
		if(ant[i].x==m and ant[i].y==n and cake)
		{
			cake=false;
			ant[i].take=true;
			ant[i].hp=min(ant[i].hp+(int)2*power[ant[i].level],(int)4*power[ant[i].level]);
		}
	}
}
void raycast(Vector2 s,Vector2 t)
{
	if(s.x==t.x)
	{
		for(int i=1;i<=6;i++)
		{
			if(!ant[i].undeath)
				continue;
			if(ant[i].x==s.x and min(s.y,t.y)<=ant[i].y and ant[i].y<=max(t.y,s.y))
				ant[i].hp-=d;
		}
		return ;
	}
	if(s.y==t.y)
	{
		if(t.x<s.x)
			swap(s.x,t.x);
		for(int i=1;i<=6;i++)
		{
			if(!ant[i].undeath)
				continue;
			if(ant[i].y==s.y and min(s.x,t.x)<=ant[i].x and ant[i].x<=max(t.x,s.x))
				ant[i].hp-=d;
		}
		return ;
	}
	float k=(s.y-t.y)/(s.x-t.x);
	float b=s.y-k*s.x;
	float nk=(-1)/k;
	float nb;
	for(int i=1;i<=6;i++)
	{
		if(!ant[i].undeath)
			continue;
		Vector2 now=Vector2(ant[i].x,ant[i].y);
		nb=now.y-nk*now.x;
		float x,y;
		x=(nb-b)/(k-nk);
		y=nk*x+nb;
		if(ant[i].x==t.x and ant[i].y==t.y)
		{
			ant[i].hp-=d;
		}
		else if(x>=(float)min(s.x,t.x) and x<=(float)max(s.x,t.x) and y>=(float)min(s.y,t.y) and y<=(float)max(s.y,t.y) and getdis(Vector2(x,y),now)<=0.5f )
		{
			ant[i].hp-=d;
		}
	}
}
void shoot()
{
	for(int j=1;j<=s;j++)
	{
		int to=-1;
		float Mindis=inf;
		for(int i=1;i<=6;i++)
		{
			if(ant[i].undeath)
			{
				float len=getdis(Vector2(sen[j].x,sen[j].y),Vector2(ant[i].x,ant[i].y));
				if(len<=r)
				{
					if(ant[i].take)
					{
						to=i;
						Mindis=-1;
						break;
					}
					else
					{
						if(len<Mindis)
						{
							Mindis=len;
							to=i;
						}
					}
				}
			}
		}
		if(to==-1)
			continue;
		if(Mindis<=r)
			raycast(Vector2(sen[j].x,sen[j].y),Vector2(ant[to].x,ant[to].y));
	}
	
	for(int i=1;i<=6;i++)
	{
		if(!ant[i].undeath)
			continue;
		if(ant[i].hp<0)
		{
			ant[i].undeath=false;
			ant[i].age=0;
			Map[ant[i].x][ant[i].y].move=false;
			cnt--;
			if(ant[i].take)
			{
				cake=true;
				ant[i].take=false;
			}
		}   
	}
}
void update()
{
	for(int i=1;i<=6;i++)
		if(ant[i].undeath and ant[i].x==1 and ant[i].y==1 and ant[i].take)
		{
			gameover(true);
			return ;
		}
	for(int i=1;i<=m;i++)
		for(int j=1;j<=n;j++)
			if(Map[i][j].cnt)
				Map[i][j].cnt--;
	for(int i=1;i<=6;i++)
		if(ant[i].undeath)
			ant[i].age++;
}

void print(void)
{
	for(int j = 1; j <= n; ++j)
    {
    	for(int i = 1; i <= m; ++i)
            putchar(Map[i][j].move ? '*' : '.');
        putchar('\n');
    }
    for(int j = 1; j <= n; ++j)
    {
    	for(int i = 1; i <= m; ++i)
            printf("%3lld", Map[i][j].cnt);
        putchar('\n');
    }
}

signed main()
{
	//freopen("P2586.out","w",stdout);
	init();
	times=1;
	while(times<=t)
	{
		respawn();
		updateMap();
		move();
		shoot();
		update();
		// printf("#%d\n", times);
		// print();
		// gameover(false);
		if(times==inf)
			break;
		times++;
	}
	if(times!=inf)
		gameover(false);
}