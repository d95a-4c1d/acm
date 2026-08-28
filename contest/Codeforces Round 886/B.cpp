#include <cstdio>
#include <utility>
#include <vector>
#include <algorithm>
const int MAXN = 100;
struct node{
    int a, b, index;
    bool operator < (const node x)
    {
        return b > x.b;
    }
};
std::vector<node> arr;
int main(void)
{
    int T; scanf("%d", &T);
    while(T--)
    {
        int n; scanf("%d", &n);
        int x, y;
        for(int i = 1; i <= n; i++) {
            scanf("%d%d", &x, &y);
            arr.push_back({x, y, i});
        }
        std::sort(arr.begin(), arr.end());
        for(auto i : arr)
        {
            if(i.a <= 10)
            {
                printf("%d\n", i.index);
                break;
            }
        }
    }
}