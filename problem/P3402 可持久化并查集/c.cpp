#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
string s[N];

int main()
{
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int n,k,m,p;cin >> n >> k >> m >> p;
    
    cin.ignore();
    for(int i = 1;i <= k;i ++)
        getline(cin,s[i]);
    if(k < (4 * n)){
        cout << "Error:cards not enough" << "\n";
        return 0;
    }
    
    for(int i = 1;i <= m;i ++){
        string t[N],t2[N];
        for(int j = 1;j <= (k / 2);j ++)
            t[j] = s[j];
        int x = 1;
        for(int j = (k / 2) + 1;j <= k;j ++,x ++)
            t2[x] = s[j];    
        
        int cnt = 1,cnt2 = 1;
        for(int j = 1;j <= k;j ++){
            if(j % 2 == 1){
                s[j] = t2[cnt2];
                cnt2 ++;
            }
            else{
                s[j] = t[cnt];
                cnt ++;
            }
        }
    }
    
    string ans[N];
    int c = 1;
    for(int i = 1;i <= k;i ++){
        if((i - 1) % n + 1 == p){
            ans[c] = s[i];
            c ++;
        }
        if(c == 5) break;
    }
    
    for(int i = 1;i <= 4;i ++)
    {
        cout << ans[i];
        if (i != 4) cout << "\n";
    }
    
    
//    cout << N << "\n";
//    cout << 100000000 << "\n";
//    
//    int x = 0;
//    for(int i = 1;i <= N;i ++) 
//        x ++;
//    cout << x;
    
    
    return 0;
}