#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN=1e2+5;
const int mod=1e9+7;

struct Matrix{ 
	int N;
	int A[MAXN][MAXN];
	Matrix(int size) : N(size) {memset(A, 0, sizeof A);}
	Matrix operator * (const Matrix &y) const{
		Matrix z(N);
		assert(N == y.N);
		for(int k=1;k<=N;++k)
			for(int i=1;i<=N;++i)
				for(int j=1;j<=N;++j)
					z.A[i][j]=(z.A[i][j]+(A[i][k]*y.A[k][j])%mod)%mod;
		z.N=N;
		return z;
	}
};

Matrix Mqpower(Matrix a,int b)
{
    Matrix ans(a.N);
    for(int i=1;i<=a.N;++i) ans.A[i][i]=1;
    while(b>0)
    {
        if(b&1)ans=ans*a;
        a=a*a;
        b>>=1;
    }
    return ans;
}

int n,k;
signed main()
{
	cin>>n>>k;
	Matrix a(n);
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j)
			cin>>a.A[i][j];
	a.N=n;
	
	Matrix ans=Mqpower(a,k);
	for(int i=1;i<=n;++i)
	{
		for(int j=1;j<=n;++j)
			cout<<ans.A[i][j]<<" ";
		cout<<endl;
	}
	return 0;
}

	// Matrix operator + (const Matrix &y){
	// 	Matrix z;		
	// 	for(int i=1;i<=N;++i)
	// 		for(int j=1;j<=M;++j)
	// 			z.A[i][j]=(A[i][j]+y.A[i][j])%mod;
	// 	z.N=N,z.M=M;
	// 	return z;
	// }
	
	// Matrix operator - (const Matrix &y){
	// 	Matrix z;
	// 	for(int i=1;i<=N;++i)
	// 		for(int j=1;j<=M;++j)
	// 			z.A[i][j]=(A[i][j]-y.A[i][j])%mod;
	// 	z.N=N,z.M=M;
	// 	return z;		
	// }