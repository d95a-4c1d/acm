#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;
int a, b;
vector<bool> vis;
vector<int> pri;

void pre(void)
{
    vis.resize(b);
    pri.reserve(b / log(b) + log(b));
    for(int i = 2; i <= b; ++i)
    {
        if(!vis[i]) pri.push_back(i);
        for(int p : pri)
        {
            if(p * i > b) break;
            vis[p * i] = true;
            if(i % p == 0) break;
        }
    }
}

int lim = sqrt(b) + 1, cnt = 0;
void sol(void)
{
    for(int i = 1; i <= lim; ++i)
        for(int j = i + 1; j <= lim; ++j)
        {
            int x = i * i + j * j;
            if(a <= x && x <= b && !vis[x]) ++cnt;
        }
}

int main(void)
{
    scanf("%d%d", &a, &b);
    pre(), sol();
    return printf("%d\n", cnt), 0;
}