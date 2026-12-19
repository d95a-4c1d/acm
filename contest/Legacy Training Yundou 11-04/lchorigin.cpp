#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
char s1[maxn],s2[maxn];
int n,sum[maxn][3],sum2[maxn];
int lst[maxn][2],e[2];
int lst2[maxn][2],e2[2];
int f[maxn];
signed main(){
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
	for(int k=n;k>=1;k--){
		if(!f[k])continue;
		int r=n,l=n-k+1;
		while(l>0){
			if(s2[r]=='1'){
				if(sum[l][2]-sum[r+1][2]<=0){
					f[k]=0;
					if(k%2==0&&s2[(l+r-1)/2]=='1')f[k/2]=0;
					break;
				}
				if(sum[r][0]){
					if(sum2[r-sum[r][0]+1]-sum2[r+1]<sum[r][0]){
						f[k]=0;
						if(k%2==0&&s2[(l+r-1)/2]=='1')f[k/2]=0;
						break;
					}
					l-=sum[r][0]-1;r-=sum[r][0]-1;
				}
				if(l<=0)break;
				int x=min(l-lst[l][0],r-lst2[r][0]);
				l-=x,r-=x;
			}else{
				if(sum[l][2]-sum[r+1][2]>0){
					f[k]=0;
					if(k%2==0&&s2[(l+r-1)/2]=='0')f[k/2]=0;
					break;
				}
				if(sum[r][1]){
					if(sum2[r-sum[r][1]+1]-sum2[r+1]>0){
						f[k]=0;
						if(k%2==0&&s2[(l+r-1)/2]=='0')f[k/2]=0;
						break;
					}
					l-=sum[r][1]-1;r-=sum[r][1]-1;
				}
				if(l<=0)break;
				int x=min(l-lst[l][1],r-lst2[r][1]);
				l-=x,r-=x;
			}
		}	
	}
	for(int i=1;i<=n;i++)putchar(f[i]+'0');
	return 0;
}