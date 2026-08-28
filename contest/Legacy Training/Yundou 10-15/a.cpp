#include <iostream>
#include <vector>
#include <string>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
typedef vector<pair<int, char>> cardlist;

enum cardset{dan, dui, shun, tonghuashun, sandaiyi};

cardset check(const cardlist &v)
{
    if(v.size() == 1) return dan;
    if(v.size() == 2) return dui;
    int pre = v.front().first - 1;
    bool tonghua = true;
    char p = v.front().second;
    for(auto i : v)
    {
        if(i.first != pre + 1) return sandaiyi;
        else pre = i.first;
        if(i.second != p) tonghua = false;
    }
    return tonghua ? tonghuashun : shun;
}

cardlist encode(int n)
{
    string tmp;
    cardlist res;
    rep(i, 1, n)
    {
        cin >> tmp;
        pair<int, char> card;
        if(tmp[1] == 'X') card.first = 10;
        else if(tmp[1] == 'J') card.first = 11;
        else if(tmp[1] == 'Q') card.first = 12;
        else if(tmp[1] == 'K') card.first = 13;
        else if(tmp[1] == 'A') card.first = 14;
        else if(tmp[1] == '2') card.first = 15;
        else card.first = tmp[1] - '0';
        card.second = tmp[0];
        res.push_back(card);
    }
    return res;
}

void print(pair<int, char> &pr)
{
    cout << pr.second;
    char tb[] = {'0','0','0','3','4','5','6','7','8','9','X','J','Q','K','A','2'};
    cout << tb[pr.first] << ' ';
}

pair<bool, pair<int, char>> find(char c, int point, cardlist &v)
{
    bool res = false;
    pair<int, char> card;
    for(auto i : v)
        if(i.first == point && i.second == c)
        {
            res = true;
            card = i;
            break;
        }
    return {res, card};
}

int main(void)
{
    int n, m;
    cin >> n;
    cardlist mycards = encode(n);
    cin >> m;
    cardlist cscards = encode(m);
    cardset type = check(cscards);
    if(type == dan)
    {
        int point = cscards.front().first, flag = 1;
        for(auto i : mycards) if(i.first > point)
        {
            print(i), flag = 0;
            break;
        }
        if(flag) cout << -1 << endl;
    }
    else if(type == dui)
    {
        int point = cscards.front().first, flag = 1;
        rep(i, 0, mycards.size()-2)
            if(mycards[i].first > point && mycards[i+1].first == mycards[i].first)
            {
                print(mycards[i]), print(mycards[i+1]), flag = 0;
                break;
            }
        if(flag) cout << -1 << endl;
    }
    else if(type == tonghuashun)
    {
        int point = cscards.front().first, m = cscards.size(), flag = 1;
        for(char c : vector<char>{'S','H','D','C'})
        {
            rep(i, point+1, 15)
            {
                bool flag2 = true;
                cardlist curr;
                rep(j, i, i + m - 1)
                {
                    auto it = find(c, j, mycards);
                    flag2 = flag2 && it.first;
                    curr.push_back(it.second);
                }
                if(flag2)
                {
                    for(auto i : curr) print(i);
                    flag = 0;
                    break;
                }
            }
            if(!flag) break;
        }
        if(flag) cout << -1 << endl;
    }
    else if(type == sandaiyi)
    {
        int point = cscards.front().first, flag = 1;
        rep(i, 0, mycards.size()-3)
            if(mycards[i].first == mycards[i+2].first && mycards[i].first > point)
            {
                rep(j, i, i + 2) print(mycards[j]);
                if(i > 0) print(mycards[i-1]);
                else print(mycards.back());
                flag = 0;
            }
        if(flag) cout << -1 << endl;
    }
    return 0;
}