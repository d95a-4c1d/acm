#include<bitsdc++.h>
#define int long long
using namespace std;
const int Max=1e5+5,inf=0x7fffffffffffffff;
int d[Max],x,y,z,h,ans=0;
priority_queue<pair<int,int> > p;
signed main()
{
	scanf("%lld%d%d%d",&h,&x,&y,&z);
	if(x>y)swap(x,y);
	if(y>z)swap(y,z);
	if(x>y)swap(x,y);
	if(x==1)
	{
		printf("%lld",h);
		return 0;
	}
	p.push(make_pair(-1,1));
	for(int i=0;i<=x-1;i++)d[i]=inf;
	//d[1]=0;
	while(!p.empty())
	{
		int L=p.top().first,now=p.top().second;
		p.pop();
		if(d[now]<=-L)
			continue;
		d[now]=-L;
		p.push(make_pair(L-y,(now+y)%x));
		p.push(make_pair(L-z,(now+z)%x));
		//printf("%lld ",L);
	}
	for(int i=0;i<x;i++)
	{
		if(d[i]==inf or d[i]>h)
			continue;
		ans+=(h-d[i])/x+1;
	}
	printf("%lld",ans);
}
