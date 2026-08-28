#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int t;
    scanf("%d", &t);
    while(t--)
    {
        int n;
        scanf("%d", &n);
        vector<int> in(2 * n);
        for(int &i : in) scanf("%d", &i);
        sort(in.begin(), in.end());
        printf("%d\n", in[n - 1] - in[0] + in[2 * n - 1] - in[n]);
        for(int i = 0; i < n; ++i) printf("%d %d\n", in[i], in[i + n]);
    }
}