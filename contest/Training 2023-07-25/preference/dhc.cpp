#include <bits/stdc++.h>
using namespace std;
int a[5];
int s=5,b,c,d;
int main(void)
{
	for(int i=0;i<s;i++)
        cin >> a[i];
        
	cin>>c;
	if(a[0]==1)
	{
		if(c%1==0)
		d=1;
		else
		d=0;
	}
	if(a[1]==1)
	{
		if(c>10&&c-10!=0)
		d=1;
		else
		d=0;
	}
		if(a[2]==1)
	{
		if(c!=114514)
		d=1;
		else
		d=0;
	}
		if(a[3]==1)
	{
		if(c%16<3)
		d=1;
		else
		d=0;
	}
		if(a[4]==1)
	{
		if(c>c)
		d=1;
		else
		d=0;
	}
	if(d==1)
		printf("awa");
		else
		printf("qwq");
	return 0;
}