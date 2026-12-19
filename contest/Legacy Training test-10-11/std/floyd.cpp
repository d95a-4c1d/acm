#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 110, mod = 1e9 + 7;
int n, m, T, f[N][N], g[N], pw[N*N], C[N][N], h[N][N];
int qpow(int a, int b){
    int now = 1;
    while(b){
        if(b & 1) now = (now * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return now;
}
void solve(){
    cin >> n >> m;
    cout << f[n][m] << '\n';
    return;
}
signed main(){
	freopen("floyd.in","r",stdin);
	freopen("floyd.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> T;
    pw[0] = 1;
    for(int i = 1; i <= 10000; i++) pw[i] = pw[i - 1] * 2 % mod;
    for(int i = 0; i <= 100; i++){
        C[i][0] = 1;
        for(int j = 1; j <= i; j++)
            C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % mod;
    }
    g[1] = 1;
    for(int i = 2; i <= 100; i++){
        g[i] = pw[i*(i - 1)/2];
        for(int j = 1; j < i; j++){
            g[i] = (g[i] - g[j]*pw[(i - j)*(i - j - 1)/2]%mod*C[i - 1][j - 1]%mod + mod)%mod;
        }
    }
    for(int i = 1; i <= 100; i++){
        for(int j = 1; j <= 100; j++) h[i][j] = g[j]*qpow(pw[j]-1, i) % mod * pw[i*(i - 1)/2] % mod;
    }
    f[0][0] = 1;
    for(int x = 1; x <= 100; x++){
        f[x][0] = pw[x*(x-1)/2];
        for(int y = 1; y <= x; y++){
            for(int i = 1; i <= y; i++){
                f[x][y] = (f[x][y] + f[x - i][y - i]*C[y - 1][i - 1] % mod) % mod;
                for(int j = 1; j <= x - y; j++) f[x][y] = (f[x][y] + f[x - i - j][y - i]*C[y - 1][i - 1]%mod*C[x-y][j]%mod*h[i][j] % mod) % mod;
            }
        }
    }
    while(T--) solve();
    return 0;
}