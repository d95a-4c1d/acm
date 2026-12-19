#include <random>
#include <algorithm>
#include <iostream>
using namespace std;
mt19937 rd(1);
struct Que{int l, r, k;} que[100000];
int main(void)
{
    int n = 100000;
    cout << n << '\n';
    for(int i = 0; i < n; ++i) cout << rd() % 400 << ' ';
    cout << '\n';
    int m = 100000;
    cout << m << endl;
    for(int len = 1; len < m; ++len)
    {
        int l = rd() % (n - len) + 1, r = l + len - 1;
        que[len-1] = {l, r, 4};
    }
    que[m-1] = {1, n, 4};
    shuffle(que, que+m, rd);
    for(int i = 0; i < m; ++i) printf("%d %d %d\n", que[i].l, que[i].r, que[i].k);
    return 0;
}