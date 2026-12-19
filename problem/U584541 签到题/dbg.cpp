#include<bits/stdc++.h>
using namespace std;

int h,r,t_s,yy;
double t_V,gd,ecgd,xv_j;

int main()
{
	cin>>h>>r;
	t_V=3.14*r*r*h;
	
	//20 000
	gd=20000/t_V;
	ecgd=gd;
	
	while(1==1)
	{
		
		gd--;
		
		if(gd==0)
		{
			break;
		}
		
		if(gd<1&&gd>0)//ceil(需要向上取整的数)，进行向上取整 
		{
			yy=1;
			xv_j=gd;
			gd=0;
			break;
		}
		
	}
	
	t_s=yy+ecgd-xv_j;
	
	cout<<t_s;
	
	return 0;
}
