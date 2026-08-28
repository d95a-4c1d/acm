#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

struct lie
{
    int id, top, cost, size;
    vector<int> que;
    vector<int>::iterator front, back;
    void mntn(void)
    {
        if(front <= back) top = *front;
        else top = -1;
        cost = 0, size = distance(front, back) + 1;
        for(auto it = front; it <= back; ++it)
            if(*it == top) ++cost;
            else break;
    }
    void updt(void)
    {
        if(size == 0) return ++back, mntn();
        if(cost == size && *back == *(back + 1)) ++cost;
        ++back, ++size;
    }
    lie(void) {}
    lie(int _id, const vector<pair<int, int>> &lst) : id(_id)
    {
        int size = 0;
        for(auto i : lst) size += i.first;
        que.reserve(size);
        for(auto i : lst)
            while(i.first--)
                que.push_back(i.second);
        front = que.begin(), back = front - 1, mntn();
    }
    int op(int x)
    {
        int cnt = 0;
        while(front <= back && *front == x) ++front, ++cnt;
        return mntn(), cnt;
    }
};

bool cmp(int x, const lie &a, const lie &b)
{
    int acost = a.top == x ? a.cost : 0;
    int bcost = b.top == x ? b.cost : 0;
    if(acost != bcost) return acost > bcost;
    if(a.size != b.size) return a.size > b.size;
    return a.id < b.id;
};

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
            sum += beit->op(x);
        }
        printf("%d\n", sum);
    }
    return 0;
}