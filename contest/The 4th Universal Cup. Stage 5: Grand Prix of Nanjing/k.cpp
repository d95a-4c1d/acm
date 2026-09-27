#include<bits/stdc++.h>
#define int long long
#define ll long long

using namespace std;

signed main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--)
    {
        int a,b,c,d;
        cin>>a>>b>>c>>d;
        if(a==1){
            if(b==1){
                if(c==2&&d==1||c==2&&d==2||c==1&&d==2||c==3&&d==3){
                    cout<<"YES\n";
                }else{
                    cout<<"NO\n";
                }
            }else if(b==10){
                if(c==2&&d==9||c==2&&d==10||c==1&&d==9||c==3&&d==8){
                    cout<<"YES\n";
                }else cout<<"NO\n";
            }else{
                if(c==2&&d==b) cout<<"YES\n";
                else cout<<"NO\n";
            }
        }else if(a==9){
            if(b==1){
                if(c==9&&d==2||c==8&&d==2||c==8&&d==1||c==7&&d==3){
                    cout<<"YES\n";
                }else{
                    cout<<"NO\n";
                }
            }else if(b==10){
                if(c==9&&d==9||c==8&&d==9||c==8&&d==10||c==7&&d==8){
                    cout<<"YES\n";
                }else cout<<"NO\n";
            }else{
                if(c==8&&d==b) cout<<"YES\n";
                else cout<<"NO\n";
            }
        }else if(b==1){
            if(a==c&&d==2) cout<<"YES\n";
            else cout<<"NO\n";
        }else if(b==10){
            if(a==c&&d==9) cout<<"YES\n";
            else cout<<"NO\n";
        }else cout<<"NO\n";


    }
    return 0;
}