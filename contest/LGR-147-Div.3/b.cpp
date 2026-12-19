#include <cstdio>
#include <algorithm>
#include <utility>
#include <vector>
struct node
{
    int a, b;
    bool operator < (const node &x)
    {
        if(a == x.a)
        {
            if(a >= 0) return b < x.b;
            else return b > x.b;
        }
        else return a < x.a;
    }
};
std::vector<node> arr;
int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; i++)
    {
        int a0;
        scanf("%d", &a0);
        arr.push_back({a0, i});
    }
    std::sort(arr.begin(), arr.end());
    for(node i : arr)
    {
        printf("%d ", i.b);
    }
    return 0;
}