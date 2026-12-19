#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int main(){
	int T=2;
	int n = 10, m=10;
	while(T--){
		cout<<n<<" "<<m<<endl;
		int sx=rnd()%n+1,sy=rnd()%n+1;
		int bx=rnd()%n+1,by=rnd()%n+1;
		while(bx==sx&&by==sy)bx=rnd()%n+1,by=rnd()%n+1;
		int tx=rnd()%n+1,ty=rnd()%n+1;
		while(tx==sx&&ty==sy||tx==bx&&ty==by)tx=rnd()%n+1,ty=rnd()%n+1;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				if(i==sx&&j==sy)cout<<'S';
				else if(i==bx&&j==by)cout<<'B';
				else if(i==tx&&j==ty)cout<<'T';
				else{
					int t=rnd()%203+1;
					if(t>=30)cout<<'.';
					else cout<<'#';
				}
			}
			cout<<endl;
		}
	}
	cout<<0<<" "<<0;
	return 0;
}
