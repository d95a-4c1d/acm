#include <iostream>
#include <string>
#define A(l, r) A[l][r]
#define SA(l, r) SA[l][r]
#define AS(l, r) AS[l][r]
#define ASB(l, r) ASA[l][r]
#define S(l, r) S[l][r]
#define rep(i, l, r) for(int i = l, i##end = r; i <= i##end; ++i)
using namespace std;
typedef long long ll;

const int MAXN = 20;
const int p = 1e9 + 7;
string s;
ll A[MAXN][MAXN];
ll SA[MAXN][MAXN];
ll AS[MAXN][MAXN];
ll ASA[MAXN][MAXN];
ll S[MAXN][MAXN];

inline bool lable(int i) {return s[i - 1] == '(' || s[i - 1] == '?';}
inline bool rable(int i) {return s[i - 1] == ')' || s[i - 1] == '?';}
inline bool starable(int i) {return s[i - 1] == '*' || s[i - 1] == '?';}
ll *toupdt;
inline void set(ll *a) {toupdt = a;}
#define add(b) (*toupdt = (*toupdt + (ll)(b) % p) % p)

int main(void)
{
    int n, k;
    cin >> n >> k >> s;
    rep(i, 1, n) S(i, i) = starable(i);
    rep(len, 2, n)
        rep(l, 1, n - len + 1)
        {
            int r = l + len - 1;
            set(&A(l, r));
            if(lable(l) && rable(r))
            {
                add(S(l+1, r-1)), add(len == 2);
                rep(m, l, r)
                    add(A(l, m) * SA(m+1, r)),
                    add(A(l, m) * A(m+1, r));
                add(A(l+1, r-1));
                add(SA(l+1, r-1));
                add(AS(l+1, r-1));
            }
            set(&SA(l, r));
            rep(m, l, r-1) add(S(l, m) * A(m+1, r));
            set(&AS(l, r));
            rep(m, l, r-1) add(A(l, m) * S(m+1, r));
            set(&S(l, r));
            add(S(l, r-1) && starable(r) && len <= k);
        }
    return cout << A(1, n) << endl, 0;
}