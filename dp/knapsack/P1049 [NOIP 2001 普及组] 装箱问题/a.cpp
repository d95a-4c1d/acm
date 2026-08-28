#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<int> v;

int solve(int id, int V)
{
    if (V < 0)
        return 0x3f3f3f3f;
        
    return min(solve(id + 1, V), solve(id + 1, V - v[id]));
}

int main(void)
{
    int V;
    scanf("%d%d", &V, &n);
    v.resize(n);

    v.push_back(4);

    for (int &vi : v)
        scanf("%d", &vi);

    sort(v.begin(), v.end());
    printf("%d\n", solve(0, V));
    return 0;
}