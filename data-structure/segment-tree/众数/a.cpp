#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
#include <list>
#include <map>
#include <set>
#define FASTIO ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
#define rep(i, l, r) for(int i = (l), i##end = (r); i <= i##end; ++i)
using namespace std;

const int MAXN = 1e6 + 114;

struct Skadi
{
    list<int> lt;
    set<pair<int, int>> st;
    unordered_map<int, set<pair<int, int>>::iterator> mp;
    void insert(int x, int num)
    {
        if(mp.count(x))
        {
            auto pr = *mp[x];
            st.erase(mp[x]);
            pr.first += num;
            if(pr.first) mp[x] = st.insert(pr).first;
            else mp.erase(x);
        }
        else mp[x] = st.insert({num, x}).first;
    }
    void print(void){for(auto i : st) cout << i.second << ": " << i.first << endl;}
    pair<int, int> mode(void)
    {
        if(st.rbegin()->first > size() / 2) return *st.rbegin();
        else return {-1, -1};
    }
    size_t size(void){return lt.size();}
    void init(void){lt.clear(), st.clear(), mp.clear();}
    void insert(pair<int, int> pr){insert(pr.second, pr.first);}
    void push_back(int x){insert(x, 1), lt.push_back(x);}
    void pop_back(void){insert(lt.back(), -1), lt.pop_back();}
} pool[4*MAXN], *skd[MAXN];

Skadi *mkskd(void)
{
    static int cnt;
    return pool[++cnt].init(), pool + cnt;
}
Skadi *mgskd(Skadi *a, Skadi *b)
{
    if(a->size() < b->size()) swap(a, b);
    for(auto i : b->lt) a->push_back(i);
    return a;
}

// int peek(list<int> que)
// {
//     int tot = 0;
//     map<int, int> bac;
//     for(int i : que)
//     {
//         tot += skd[i]->size();
//         for(auto pr : skd[i]->st)
//             bac[pr.second] += pr.first;
//     }
//     pair<int, int> maxx = {0, 0};
//     for(auto i : bac) if(i.second > maxx.second) maxx = i;
//     return maxx.second > tot / 2 ? maxx.first : -1;
// }
pair<int, int> peek(vector<int>&que, int l, int r)
{
    if(l != r)
    {
        int m = (l + r) / 2;
        pair<int, int> lp = peek(que, l, m), rp = peek(que, m + 1, r);
        if(lp != rp) return max(lp, rp);
        else return {lp.first + rp.first, lp.second};
    }
    else return skd[que[l]]->mode();
}


int main(void)
{
    // FASTIO;
    int n, q, l, a;
    cin >> n >> q;
    rep(i, 1, n)
    {
        skd[i] = mkskd();
        rep(j, 1, (cin >> l, l)) cin >> a, skd[i]->push_back(a);
    }
    rep(i, 1, q)
    {
        int op, x, y, m, x1, x2, x3;
        vector<int> que;
        switch (cin >> op, op)
        {
        case 1:
            cin >> x >> y;
            skd[x]->push_back(y);
            break;

        case 2:
            cin >> x;
            skd[x]->pop_back();
            break;

        case 3:
            rep(j, 1, (cin >> m, m)) cin >> x, que.push_back(x);
            cout << peek(que, 0, m - 1).second << endl;
            que.clear();
            break;

        case 4:
            cin >> x1 >> x2 >> x3;
            skd[x3] = mgskd(skd[x1], skd[x2]);
            break;
        }
    }
}