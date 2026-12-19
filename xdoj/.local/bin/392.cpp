#include <stdio.h>
int compare(int,int);
int main(void) { int n, a[100]; scanf("%d", &n); for (int i=0;i<n;++i) scanf("%d", &a[i]); for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(compare(a[j],a[i])>0) { int t=a[i];a[i]=a[j];a[j]=t; } for(int i=0;i<n;++i) printf("%d%c",a[i],i==n-1?'\n':' '); return 0; }
int compare(int x, int y)
{
    if (x % 2 != y % 2)
        return y % 2 - x % 2;
    return x - y;
}
