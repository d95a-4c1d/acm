#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <vector>
#include <iostream>
using namespace std;

using ll = long long;

const int MAXN = 1e6 + 5;
const set<string> S = {"cpc", "ccpc", "ccs", "cs", "c", "s", "pc", "pccs", ""};

vector<int> e[MAXN];
map<string, ll> mp[MAXN];
char str[MAXN];
ll ans;

void dfs(int u, int p)
{
    mp[u][str[u] + ""] = 1;
    map<string, ll> tmp;
    for (int v : e[u]) if (v != p)
    {
        dfs(v, p);
        for (const auto &s : S)
        {
            auto us = str[u] + s;
            if (S.count(us))
                mp[u][us] += mp[v][s];
            tmp[s] += mp[v][s];
        }
    }
    ans += tmp["ccpc"];
    ans += tmp["pccs"];
    for (int v : e[u]) if (v != p)
    {
        if (str[u] == 'c')
        {
            ans += mp[v]["s"] * (tmp["cpc"] - mp[v]["cpc"]);
            ans += mp[v]["cs"] * (tmp["pc"] - mp[v]["pc"]);
        }
        else if (str[u] == 'p')
        {
            ans += mp[v]["ccs"] * (tmp["c"] - mp[v]["c"]);
        }
    }
}
