#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <unordered_map>
#define int long long
using namespace std;
#define gcd(x, y) __gcd((x), (y))

const int MAXN = 1e7;
const int INF = 0x3f3f3f3f3f3f3f3f;
vector<int> primes;
bool notprime[MAXN + 5];
int f[1000][1000];

void init(void)
{
    for (int i = 2; i <= MAXN; ++i)
    {
        if (!notprime[i])
            primes.push_back(i);
        for (int p : primes) {
            if (i * p > MAXN) break;
            notprime[i * p] = true;
            if (i % p == 0) break;
        }
    }
}

vector<int> getp(int x)
{
    int n=x;
    vector<int> p;
    for(int i=2;i*i<=x;i++)
    {
        if(n%i==0)
        {
            p.push_back(i);
            while(n%i==0) n/=i;
        }
    }
    if(n>1) p.push_back(n);
    return p;
}

int work(int x,vector<int> &p)
{
    int res=0,k=p.size();
    for(int now=1;now<(1<<k);now++)
    {
        int ji=1,cnt=0;
        for(int i=0;i<k;i++)
        {
            if(now&(1<<i))
            {
                if(ji*p[i]>x) {ji=x+1;break;}
                ji*=p[i];
                cnt++;
            }
        }
        int add=x/ji;
        if(cnt&1) res+=add;
        else res-=add;
    }
    return x-res;
}

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    init();
    int T;
    cin>>T;
    while(T--)
    {
        int l,r,n;
        cin>>l>>r>>n;
        if (n == 2)
        {
            cout << 1 << '\n';
            continue;
        }
        vector<int> p=getp(n);
        int lastp = *prev(lower_bound(primes.begin(), primes.end(), n));
        if (lastp < r)
        {
            // Floyd
            int be = max(l, lastp + 1), ed = n;
            for (int i = be; i <= ed; ++i)
                for (int j = i + 1; j <= ed; ++j)
                    f[i - be + 1][j - be + 1] = gcd(i, j), f[j - be + 1][i - be + 1] = INF;
            for (int k = be; k <= ed; ++k)
                for (int i = be; i <= ed; ++i)
                    for (int j = be; j <= ed; ++j)
                        if (i < k && k < j)
                            f[i - be + 1][j - be + 1] = min(f[i - be + 1][j - be + 1], f[i - be + 1][k - be + 1] + f[k - be + 1][j - be + 1]);
            int cnt, ans;
            if (lastp >= l)
                cnt=work(lastp,p)-work(l-1,p), ans=2*(lastp-l+1)-cnt;
            else
                cnt = 0, ans = 0;
            for (int i = be; i <= r; ++i)
                ans += f[i - be + 1][n - be + 1];
            cout << ans << '\n';
        }
        else
        {
            int cnt=work(r,p)-work(l-1,p);
            int ans=2*(r-l+1)-cnt;
            cout<<ans<<'\n';
        }
    }
    return 0;
}