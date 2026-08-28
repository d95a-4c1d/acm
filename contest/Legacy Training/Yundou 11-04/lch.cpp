#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
char s1[maxn],s2[maxn];
int n,sum[maxn][3],sum2[maxn];
int lst[maxn][2],e[2];
int lst2[maxn][2],e2[2];
int f[maxn];

void deal(int k)
{
	if(!f[k])return;
	int r=n,l=n-k+1;
	while(l>0){
		int s = s2[r] - '0';
		if((sum[l][2]-sum[r+1][2]>0)^s){
			f[k]=0;
			if(k&1==0&&s2[(l+r-1)/2]=='0'+s)f[k/2]=0;
			break;
		}
		if(sum[r][s^1]){
			if((1-2*s)*(sum2[r-sum[r][s^1]+1]-sum2[r+1])>-s*sum[r][0]){
				f[k]=0;
				if(k&1==0&&s2[(l+r-1)/2]=='0'+s)f[k/2]=0;
				break;
			}
			l-=sum[r][s^1]-1;r-=sum[r][s^1]-1;
		}
		if(l<=0)break;
		int x=min(l-lst[l][s^1],r-lst2[r][s^1]);
		l-=x,r-=x;
	}
}

signed main(){
	// freopen("a.in","r",stdin);
	// freopen("a.out","w",stdout);
	scanf("%d",&n);
	scanf("%s",s1+1);
	scanf("%s",s2+1);
	for(int i=1;i<=n;i++)f[i]=1;
	for(int i=n;i>=1;i--){
		sum[i][0]=sum[i+1][0];
		sum[i][1]=sum[i+1][1];
		sum[i][2]=sum[i+1][2];
		sum2[i]=sum2[i+1];
		if(s2[i]=='1')sum2[i]++;
		if(s1[i]=='1')sum[i][2]++,sum[i][0]=0,sum[i][1]++;
		else sum[i][2]--,sum[i][0]++,sum[i][1]=0;
	}
	for(int i=1;i<=n;i++){
		lst[i][0]=e[0];
		lst[i][1]=e[1];
		lst2[i][0]=e2[0];
		lst2[i][1]=e2[1];
		e[s1[i]-'0']=i;
		e2[s2[i]-'0']=i;
	}
	int k;
	for(k=n;k>=1;k-=4){
		deal(k);
		deal(k-1);
		deal(k-2);
		deal(k-3);
	}
	for(;k>=1;k--){
		deal(k);
	}
	for(int i=1;i<=n;i++)putchar(f[i]+'0');
	putchar('\n');
	return 0;
}