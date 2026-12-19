#include<bits/stdc++.h>
using namespace std;
const int maxn=3000+5;
int T,n,m,H,score;
struct coin{
	int kind,num;
};
int top[maxn],now[maxn],nowcnt[maxn],cnt[maxn],h[maxn],s[maxn];
coin a[maxn][maxn];
void clear(){
	score=0;
	for(int i=0;i<=m+1;i++)for(int j=0;j<=n+1;j++)a[i][j]={0,0};
	for(int i=0;i<=m+1;i++)top[i]=now[i]=1,h[i]=cnt[i]=nowcnt[i]=0;
}
signed main(){
	// freopen("mole.in","r",stdin);
	// freopen("mole.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n>>m>>H;
		clear();
		for(int i=1,k;i<=m;i++){
			cin>>k;
			int num,kind,lstkind=0,tp=0;
			while(k--){
				cin>>num>>kind;
				if(kind==lstkind)a[i][tp].num+=num;
				else a[i][++tp]={kind,num},lstkind=kind;
			}
		}
		for(int i=1;i<=n;i++)cin>>s[i];
		for(int dy=1;dy<=n;dy++){
			//for(int i=1;i<=m;i++){
				//cout<<i<<':'<<now[i]<<' '<<nowcnt[i]<<' '<<top[i]<<' '<<cnt[i]<<' '<<h[i]<<endl;
			//}
			int f=0;
			for(int i=1;i<=m;i++){
				if(a[i][top[i]].num>cnt[i]){
					h[i]++;
					cnt[i]++;
				}else{
					h[i]++;
					cnt[i]=1;
					top[i]++;
				}
				if(h[i]>H){
					f=1;
					break;
				}
			}
			if(f)break;
			int t=0,mx1=0,mx2=0;
			for(int i=1;i<=m;i++){
				if(!h[i])continue;
				if(a[i][now[i]].kind==s[dy]){
					int r;
					if(now[i]==top[i])r=cnt[i]-nowcnt[i];
					else r=a[i][now[i]].num-nowcnt[i];
					if(r==mx1){
						if(h[i]>mx2){
							t=i;
							mx1=r;
							mx2=h[i];
						}
					}else if(r>mx1){
						t=i;
						mx1=r;
						mx2=h[i];
					}
				}
			}
			
			if(!t)continue;
			h[t]-=mx1;
			score+=mx1;
			if(now[t]==top[t]){
				nowcnt[t]=cnt[t];
				if(cnt[t]==a[t][top[t]].num)now[t]++,nowcnt[t]=0;
			}else now[t]++,nowcnt[t]=0;
		}
		cout<<score<<'\n';
	}
	
	
	return 0;
}

