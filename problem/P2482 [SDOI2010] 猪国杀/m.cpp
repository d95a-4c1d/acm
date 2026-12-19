#include<bits/stdc++.h>
using namespace std;
const long long MAXN=1e6+10;
long long b[MAXN];

long long f(long long n){
    cout << "f(" << n << ")\n";

	if(n<2)
        return 1;

    int a = f(n-1) + f(n-2);
    return a;
}

int main(){
	long long n;
    
	cin>>n;
    
    cout<<f(n);
	
    return 0;
}

/*

总共走 0 级：1


总共走 1 级：1
1

总共走 2 级：2
1 1
2

总共走 3 级：3
1 1 1
1 2
2 1

总共走 4 级：5
1 1 2
2 2
1 1 1 1
1 2 1
2 1 1

*/