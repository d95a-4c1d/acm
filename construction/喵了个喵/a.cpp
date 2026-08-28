#include <assert.h>
#include <cstdio>
#include <list>
#include <set>
#include <vector>
#include <utility>
#include <functional>
using namespace std;

enum pos_type{none, top, btm};

struct re{int a, b;};

void print(const vector<pair<int, int>> &output)
{
    printf("%d\n", (int)output.size());
    for(const auto &i : output)
    {
        if(i.first == -1) printf("1 %d\n", i.second + 1);
        else printf("2 %d %d\n", i.first + 1, i.second + 1);
    }
}

struct solution
{
    #define sp *empty.cbegin()
    //input
    int n, m, k;
    vector<int> cardset;

    // state
    bool meowing;
    int meowend;

    // stack
    vector<list<int>> stks;
    set<int> one, empty;

    // card
    vector<int> at, lst;
    vector<pos_type> pos;

    // output
    vector<pair<int, int>> out;
    void pre(int id)
    {
        one.erase(id), empty.erase(id);
        for(const int &i : stks[id])
            at[i] = -1, pos[i] = none;
    }
    void check(int id)
    {
        list<int> &s = stks[id];
        if(s.size() == 0) return empty.insert(id), void();
        if(s.size() == 1) one.insert(id);
        int cnt = 1;
        for(auto it = s.cbegin(); it != s.cend(); ++it, ++cnt)
        {
            at[*it] = id;
            if(cnt == (int)s.size()) pos[*it] = top;
            else if(cnt == 1) pos[*it] = btm;
            else pos[*it] = none;
        }
    }
    void op1(int id, int card)
    {
        pre(id);
        list<int> &s = stks[id];
        if(!s.empty() && s.back() == card) s.pop_back();
        else s.push_back(card);
        check(id);
        out.push_back({-1, id});
    }
    void op2(int id1, int id2)
    {
        pre(id1), pre(id2);
        stks[id1].pop_front();
        stks[id2].pop_front();
        check(id1), check(id2);
        out.push_back({id1, id2});
    }
    void meow(void)
    {
        for(int i = 0; i < k; ++i) lst[i] = at[i];
    }
    solution(int _n, int _m, int _k) : n(_n), m(_m), k (_k),
        cardset(_m), meowing(false), meowend(-1), stks(_n), at(_k), lst(_k), pos(_k)
    {
        for(int &i : cardset) scanf("%d", &i), --i;
        for(int i = 0; i < n; ++i) check(i);
        for(auto p = cardset.cbegin(); p != cardset.cend(); ++p)
        {
            if(*p == meowend) meowing = false, meowend = -1;
            if(meowing) op1(lst[*p], *p);
            else if(pos[*p] == top) op1(at[*p], *p);
            else if(pos[*p] == btm)
            {
                if(empty.empty()) print(out);
                assert(!empty.empty());
                int tmpsp = sp, tmpat = at[*p];
                op1(tmpsp, *p), op2(tmpat, tmpsp);
            }
            else
            {
                if(!one.empty()) op1(*one.cbegin(), *p);
                else if(empty.size() > 1 || meowing) op1(sp, *p);
                else
                {
                    meow();
                    meowing = true;
                    int nxtbtm = -1;
                    for(auto q = p + 1; q != cardset.end(); ++q)
                        if(pos[*q] == btm || !pos[*q]) {nxtbtm = *q; break;}
                    meowend = nxtbtm;
                    if(nxtbtm == -1 || nxtbtm == *p) op1(sp, *p);
                    else
                    {
                        int btmtop = stks[at[nxtbtm]].back(), cnt = 0;
                        for(auto q = p + 1; *q != nxtbtm && q != cardset.end(); ++q)
                            if(*q == btmtop) ++cnt;
                        if(cnt % 2 == 0) op1(at[nxtbtm], *p);
                        else op1(sp, *p);
                    }
                }
            }
        }
    }
};

int main(void)
{
    int T;
    scanf("%d", &T);
    while(T--)
    {
        int n, m, k;
        scanf("%d%d%d", &n, &m, &k);
        print(solution(n, m, k).out);
    }
    return 0;
}

//  ด้้้้้็้้้็็็็็้้้้้็็็็็้้้้้้็็็็็้้้้้็็็็็้้้้้้็็็็็้้้้้็็็็็้้้้้้็็็็็้้้้้็็็็็้้้้้้็็这个人不懒，但还是什么都没写