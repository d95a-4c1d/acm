#include<bits/stdc++.h>
using namespace std;
long long a,b,sum;



int main(void)
{
    cin>>a;
    for(b=1;b<=a-1;)
    {  
        b=b+1;
        sum=sum+b;
    }
    printf("%lld",a);
    return 0;
}