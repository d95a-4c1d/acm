#include <bits/stdc++.h>
using namespace std;
template <typename T>
void read(T& x) {
    char c;int f{1};
    do x=(c=getchar())^48;
    while (!isdigit(c)&&c!='-');
    if (x==29) f=-1,x=0;
    while (isdigit(c=getchar()))
        x=(x<<3)+(x<<1)+(c^48);
    x*=f;
}
template <typename T,typename ...Args>
void read(T& x,Args&... args) {read(x);read(args...);}
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
int randint(int l,int r) {return rnd()%(r-l+1)+l;}
const int N{27};
int a[N+5];
deque<int> q[10];
int main() {
    int Q{0};
    while (true) {
        Q+=1;
        int T{1};
        freopen("1.in","w",stdout);
        printf("%d\n",T);
        // while (T--) {
            int n{randint(2,3)},m{0},k{2*n-1};
            for (int i{1};i<=k;++i)
                for (int j{1},w{(randint(1,4)>>2)+1<<1};j<=w;++j) // 生成多对卡牌的概率，因为过大不方便调试所以开的 1/4
                    a[++m]=i;
            shuffle(a+1,a+1+m,rnd);
            printf("%d %d %d\n",n,m,k);
            for (int i{1};i<=m;++i) printf("%d ",a[i]);
            puts("");
            fclose(stdout);
            system("./a < 1.in > 1.out");
            freopen("1.out","r",stdin);
            int op;read(op);
            if (op<m||op>m*2) {
                fprintf(stderr,"E: operation number out of range.");
                return 0;
            }
            int pt{1};
            while (op--) {
                int o;read(o);
                if (o==1) {
                    if (pt>m) {
                        fprintf(stderr,"E: number of op 1 out of range.");
                        return 0;
                    }
                    int x,y{a[pt++]};read(x);
                    if (q[x].size()&&q[x].back()==y) q[x].pop_back();
                    else q[x].push_back(y);
                } else {
                    int x,y;read(x,y);
                    if (q[x].empty()||q[y].empty()) {
                        fprintf(stderr,"E: stack empty when executing op 2.");
                        return 0;
                    }
                    if (q[x].front()==q[y].front()) q[x].pop_front(),q[y].pop_front();
                }
            }
            for (int i{1};i<=n;++i)
                if (q[i].size()) {
                    fprintf(stderr,"Wrong Answer.");
                    return 0;
                }
        // }
        fprintf(stderr,"AC on #%d\n",Q);
    }
    return 0;
}