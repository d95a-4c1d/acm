#include <cstdio>
#include <bitset>
#define popcnt(x) (bitset<32>(x).count())
using namespace std;

int a[25];

int main(void)
{
    int n;
    scanf("%d", &n);
    if(n > 22) return 0;
    for(int i = 0; i < n; ++i)
        scanf("%d", a + i);
    int U = (1 << n) - 1;
    for(int S = 0; S < )
}