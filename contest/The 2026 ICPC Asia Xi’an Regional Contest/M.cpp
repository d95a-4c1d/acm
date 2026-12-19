#include<bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll T=1;
    cin>>T;
    while(T--){
        ll n;
        cin>>n;
        string s1,s2,s3,s4,s5;
        // for (int i = 1; i <= n;)
        // {
        //     char ch;
        //     if (isalph(ch = getchar()))

        // }
        cin>>s1>>s2>>s3>>s4;
        
        ll cnt1=2000,cnt2=2000,cnt3=2000,cnt4=2000;
        ll ccnt1=0,ccnt2=0,ccnt3=0,ccnt4=0;
        bool a=1, b=1, c=1, d=1;
        for(ll i=0;i<s1.size();i++){
            if(s1[i]=='H'){
                ccnt1++;
            }else{
                ccnt1=0;
            }
            if(s1[i]=='J') cnt1-=50;
            if(s1[i]=='A') cnt1-=100;
            if(s1[i]=='M') cnt1-=200;

            if(s2[i]=='H'){
                ccnt2++;
            }else{
                ccnt2=0;
            }
            
            if(s2[i]=='J') cnt2-=50;
            if(s2[i]=='A') cnt2-=100;
            if(s2[i]=='M') cnt2-=200;

            if(s3[i]=='H'){
                ccnt3++;
            }else{
                ccnt3=0;
            }
           
            if(s3[i]=='J') cnt3-=50;
            if(s3[i]=='A') cnt3-=100;
            if(s3[i]=='M') cnt3-=200;
            
            if(s4[i]=='H'){
                ccnt4++;
            }else{
                ccnt4=0;
            }
            
            if(s4[i]=='J') cnt4-=50;
            if(s4[i]=='A') cnt4-=100;
            if(s4[i]=='M') cnt4-=200;

            if(ccnt1==100){
                if (b) cnt2+=30;
                if (c) cnt3+=30;
                if (d) cnt4+=30;
                ccnt1=0;
            }
            if(ccnt2==100){
                if (a) cnt1+=30;
                if (c) cnt3+=30;
                if (d) cnt4+=30;
                ccnt2=0;
            }
            if(ccnt3==100){
                if (b) cnt2+=30;
                if (a) cnt1+=30;
                if (d) cnt4+=30;
                ccnt3=0;
            }
            if(ccnt4==100){
                if (b) cnt2+=30;
                if (a) cnt1+=30;
                if (c) cnt3+=30;
                ccnt4=0;
            }
            if(cnt1>2000) cnt1=2000;
            if(cnt1<=0) cnt1=0,a=0; 
            if(cnt2>2000) cnt2=2000;
            if(cnt2<=0) cnt2=0,b=0;
            if(cnt3>2000) cnt3=2000;
            if(cnt3<=0) cnt3=0,c=0;
            if(cnt4>2000) cnt4=2000;
            if(cnt4<=0) cnt4=0,d=0;

        }
        cout<<cnt1<<" "<<cnt2<<" "<<cnt3<<" "<<cnt4<<"\n";
    }
    return 0;
}