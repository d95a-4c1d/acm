#include <iostream>
using namespace std;
using uint = unsigned int;


bool line_ok(uint x)
{
    if (__builtin_popcount(x) != 3)
        return false;

    for (uint t = (1 << 6) | x; t ; t >>= 1)
        if (__builtin_ctz(t) > 2)
            return false;
        
    for (uint t = (1 << 6) | ~x; t ; t >>= 1)
        if (__builtin_ctz(t) > 2)
            return false;

    return true;
}


int cnt;
bool vis[20];
uint tb[20], s[6];

uint get_line(int d)
{
    uint ans = 0;
    for (int i = 0; i < 6; ++i)
        ans |= (s[i] >> d) & 1, ans <<= 1;
    return ans;
}

bool check(void)
{
    bool buc[64] = {0};
    for (int i = 0; i < 6; ++i)
    {
        uint curr = get_line(i);
        if (!line_ok(curr) || buc[curr])
            return false;
        buc[curr] = 1;
    }

    for (int i = 0; i < 6; ++i)
        for (int j = 0; j < 6; ++j)
            cout << ((s[i] >> j) & 1);

    return true;
}

void dfs(int d)
{
    if (d == 6)
        return check() ? exit(0) : void();

    for (int i = 0; i < cnt; ++i)
        if (!vis[i])
            s[d] = tb[i], vis[i] = 1, dfs(d + 1), vis[i] = 0;
}


int main(void)
{
    for (int i = 0; i < 64; ++i)
        if (line_ok(i))
            tb[cnt++] = i;

    for (int i = 0 ; i < cnt; ++i)
    {
        for (int j = 0; j < 6; ++j)
            cout << ((tb[i] >> j) & 1);
        cout << '\n';
    }

    dfs(0);
}