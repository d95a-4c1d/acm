#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <list>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

struct lie
{
    int id, top, cost, size;
    list<int> bak, set;
    void mntn(void)
    {
        if(!set.empty()) top = set.back();
        else top = -1;
        cost = 0, size = set.size();
        for(auto it = set.crbegin(); it != set.crend(); ++it)
            if(*it == top) ++cost;
            else break;
    }
    void updt(void)
    {
        int x = bak.back();
        bak.pop_back();
        if(size == 0) return set.push_front(x), mntn();
        if(size > 0 && cost == size && set.front() == x) ++cost;
        set.push_front(x), ++size;
    }
    lie(void) {}
    lie(int _id, const vector<pair<int, int>> &lst) : id(_id)
    {
        for(auto i : lst)
            while(i.first--) bak.push_front(i.second);
        mntn();
    }
};

clock_t pre;

int op(lie &l1, int x)
{
    int cnt = 0;
    while(!l1.set.empty() && l1.set.back() == x)
        l1.set.pop_back(), ++cnt;
    return l1.mntn(), cnt;
}

bool cmp(int x, const lie &a, const lie &b)
{
    int acost = a.top == x ? a.cost : 0;
    int bcost = b.top == x ? b.cost : 0;
    if(acost != bcost) return acost > bcost;
    if(a.size != b.size) return a.size > b.size;
    return a.id < b.id;
};

void logbegin(void)
{
    static int cnt = 0;
    printf("Time log #%d:", ++cnt);
    pre = clock();
}
void logend(void)
{
    clock_t now = clock();
    printf("%ld\n", clock() - pre);
}


int main(void)
{
    // freopen("mole.in", "r", stdin);
    // freopen("mole.out", "w", stdout);
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n, m, h;
        scanf("%d%d%d", &n, &m, &h);
        vector<lie> lies(m);
        int id = 0;
        for(lie &i : lies)
        {
            int k;
            scanf("%d", &k);
            vector<pair<int, int>> v;
            pair<int, int> _;
            while(k--)
                scanf("%d%d", &_.first, &_.second),
                v.push_back(_);
            i = lie(++id, v);
        }
        vector<int> hand(n);
        for(int &i : hand) scanf("%d", &i);
        auto it = hand.begin();
        int sum = 0;
        while(it != hand.end())
        {
            bool flag = false;
            for(lie &i : lies)
            {
                i.updt();
                if(i.size > h)
                {
                    flag = true;
                    break;
                }
            }
            if(flag) break;
            int x = *it++;
            
            // sort(lies.begin(), lies.end(), cmp);
            // sum += op(lies.front(), x);
            lie best = lies.front();
            auto beit = lies.begin();
            for(auto it = lies.begin(); it != lies.end(); ++it)
                if(cmp(x, *it, best)) best = *it, beit = it;
            sum += op(*beit, x);
        }
        printf("%d\n", sum);
    }
    return 0;
}