#include "iostream"
#include "algorithm"
#include "cstring"
#include "cstdio"
#include "cmath"
#include "vector"
#include "map"
#include "set"
#include "queue"
using namespace std;
#define MAXN 200006
//#define int long long
#define rep(i, a, b) for (int i = (a), i##end = (b); i <= i##end; ++i)
#define per(i, a, b) for (int i = (a), i##end = (b); i >= i##end; --i)
#define pii pair<int,int>
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define eb emplace_back
#define vi vector<int>
#define all(x) (x).begin() , (x).end()
#define mem( a ) memset( a , 0 , sizeof a )
typedef long long ll;
const int P = 998244853;
int n , m;
int A[MAXN] , p10[MAXN] , pp[MAXN];

int qm( int x ) {
	return x < P ? x : x - P;
}

int w8( int l ) {
	if( l == 0 ) return 0;
	return pp[l - 1];
}

void solve() {
	scanf("%d",&n);
	int len = ( n + 6 ) / 7 , res = 0;
	if( n == 2 ) res = 1;
	else if( n == 3 ) res = 7;
	else if( n == 4 ) res = 4;
	else if( n == 5 ) res = 2;
	else if( n == 6 ) res = 0;
	else if( n == 10 ) res = 22; 
	else if( n % 7 == 0 ) res = w8( len );
	else if( n % 7 == 1 ) res = qm( w8( len - 2 ) + p10[len - 1] );
	else if( n % 7 == 2 ) res = qm( w8( len - 1 ) + p10[len - 1] );
	else if( n % 7 == 3 ) res = qm( w8( len - 3 ) + p10[len - 1] * 2 % P );
	else if( n % 7 == 4 ) res = qm( w8( len - 2 ) + p10[len - 1] * 2 % P );
	else if( n % 7 == 5 ) res = qm( w8( len - 1 ) + p10[len - 1] * 2 % P );
	else res = qm( w8( len - 1 ) + p10[len - 1] * 6ll % P );
	printf("%d\n",res);
}

signed main() {
	freopen("stick.in","r",stdin);
	freopen("stick.out","w",stdout);
	pp[0] = 8 , p10[0] = 1;
	rep( i , 1 , 100000 ) pp[i] = ( pp[i - 1] * 10ll % P + 8 ) % P , p10[i] = p10[i - 1] * 10ll % P;
    int T;cin >> T;while( T-- ) solve();
//    solve();
}