#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <set>
#include <algorithm>
using namespace std;

int COL[128];

int number(int card)
{
    return card / 4;
}

int color(int card)
{
    return card % 4;
}


int make_card(int num, int col)
{
    return num * 4 + col;
}

int make_card(string s)
{
    int num = COL[(int)s[0]];
    int col = COL[(int)s[1]];
    return make_card(num, col);
}

using ai5 = array<int, 5>;

struct type
{
    int key;
    ai5 cards;

    friend bool operator < (const type &lhs, const type &rhs)
    {
        if (lhs.key != rhs.key)
            return lhs.key < rhs.key;
        
        int a[5], b[5];
        for (int i = 0; i < 5; ++i)
        {
            a[i] = number(lhs.cards[i]);
            b[i] = number(rhs.cards[i]);
        }
        for (int i = 0; i < 5; ++i)
            if (a[i] != b[i])
                return a[i] < b[i];
        return false;
    }
    friend bool operator > (const type &lhs, const type &rhs)
    {
        return rhs < lhs;
    }
};

type high(ai5 cards)
{
    sort(cards.begin(), cards.end());
    return type{1000, cards};
}

type two(ai5 cards)
{
    sort(cards.begin(), cards.end(), greater<>());
    int a[5];
    for (int i = 0; i < 5; ++i)
        a[i] = number(cards[i]);

    for (int i = 1; i < 5; ++i)
    {
        if (a[i] == a[i - 1])
        {
            if (i > 1)
            {
                swap(cards[i - 1], cards[0]);
                swap(cards[i], cards[1]);
                return type{2000, cards};
            }
        }
    }

    return type{-1, cards};
}

type two2(ai5 cards)
{
    sort(cards.begin(), cards.end(), greater<>());
    int a[5];
    for (int i = 0; i < 5; ++i)
        a[i] = number(cards[i]);

    if (a[0] == a[1] && a[2] == a[3])
        return type{3000, cards};
    if (a[0] == a[1] && a[3] == a[4])
    {
        swap(cards[4], cards[2]);
        return type{3000, cards};
    }
    if (a[1] == a[2] && a[3] == a[4])
    {
        swap(cards[0], cards[2]);
        swap(cards[4], cards[2]);
        return type{3000, cards};
    }
    return type{-1, cards};
}

type three(ai5 cards)
{
    sort(cards.begin(), cards.end(), greater<>());
    int a[5];
    for (int i = 0; i < 5; ++i)
        a[i] = number(cards[i]);

    if (a[0] == a[1] && a[1] == a[2])
    {
        return type{3000, cards};
    }
    if (a[1] == a[2] && a[2] == a[3])
    {
        swap(cards[0], cards[3]);
        return type{4000, cards};
    }
    if (a[2] == a[3] && a[3] == a[4])
    {
        swap(cards[0], cards[3]);
        swap(cards[1], cards[4]);
        return type{4000, cards};
    }
    return type{-1, cards};
}

type straight(ai5 cards)
{
    sort(cards.begin(), cards.end(), greater<>());
    int a[5];
    for (int i = 0; i < 5; ++i)
        a[i] = number(cards[i]);

    if (a[0] == 14 && a[4] == 2)
    {
        // int col = color(cards[4]);
        // cards[4] = cards[3];
        // cards[3] = cards[2];
        // cards[2] = cards[1];
        // cards[1] = cards[0];
        // cards[0] = card(1, col);
        cards[0] = make_card(1, color(cards[0]));
        a[0] = 1;
        reverse(cards.begin() + 1, cards.begin() + 5);
        reverse(a + 1, a + 5);
        reverse(cards.begin(), cards.begin() + 5);
        reverse(a, a + 5);
    }

    for (int i = 1; i < 5; ++i)
    {
        if (a[i] != a[i - 1] - 1)
            return type{-1, cards};
    }
    return type{5000, cards};
}

type flush(ai5 cards)
{
    sort(cards.begin(), cards.end(), [](int a, int b){
        if (color(a) != color(b))
            return color(a) < color(b);
        return number(a) > number(b);
    });
    
    for (int i = 1; i < 5; ++i)
    {
        if (color(cards[i]) != color(cards[i - 1]))
           return type{-1, cards};
    }
    
    return type{6000, cards};
}

type house(ai5 cards)
{
    sort(cards.begin(), cards.end(), greater<>());
    int a[5];
    for (int i = 0; i < 5; ++i)
        a[i] = number(cards[i]);
    
    if (a[0] == a[1] && a[1] == a[2] && a[3] == a[4])
        return type{7000, cards};
    else if (a[0] == a[1] && a[2] == a[3] && a[3] == a[4])
    {
        reverse(cards.begin(), cards.end());
        return type{7000, cards};
    }
    return type{-1, cards};
}

type four(ai5 cards)
{
    sort(cards.begin(), cards.end());
    
    int a[5];
    for (int i = 0; i < 5; ++i)
        a[i] = number(cards[i]);
    
    if (a[0] == a[1] && a[1] == a[2] && a[2] == a[3])
    {
        return type{8000, cards};
    }
    else if (a[1] == a[2] && a[2] == a[3] && a[3] == a[4])
    {
        reverse(cards.begin(), cards.end());
        return type{8000, cards};
    }
    return type{-1, cards};
}

type straight_flush(ai5 cards)
{
    type ts = straight(cards);
    type tf = flush(cards);
    if (ts.key == -1 || tf.key == -1)
        return {-1, cards};
    return {9000, cards};
}

type best(ai5 cards)
{
    return max({
        straight_flush(cards),
        four(cards),
        house(cards),
        flush(cards),
        straight(cards),
        three(cards),
        two2(cards),
        two(cards),
        high(cards)
    });
}

int main(void)
{
    COL['C'] = 0;
    COL['D'] = 1;
    COL['H'] = 2;
    COL['D'] = 3;
    COL['A'] = 14;
    COL['J'] = 11;
    COL['Q'] = 12;
    COL['K'] = 13;
    COL['2'] = 2;
    COL['3'] = 3;
    COL['4'] = 4;
    COL['5'] = 5;
    COL['6'] = 6;
    COL['7'] = 7;
    COL['8'] = 8;
    COL['9'] = 9;
    COL['T'] = 10;

    int T;
    cin >> T;
    while (T--)
    {
        ai5 c, p;
        for (int i = 0; i < 4; ++i)
        {
            string s;
            cin >> s;
            c[i] = make_card(s);
        }
        for (int i = 0; i < 4; ++i)
        {
            string s;
            cin >> s;
            p[i] = make_card(s);
        }

        int Win = -1;
        for (int ic = 2; ic <= 14; ++ic)
            for (int jc = 0; jc <= 3; ++jc)
            {
                int c_new = make_card(ic, jc);
                int win = 1;
                bool flag = false;
                for (int i = 0; i < 4; ++i)
                    if (c_new == c[i])
                    {
                        flag = true;
                        break;
                    }
                if (flag)
                    continue;
                c[4] = c_new;
                
                for (int ip = 2; ip <= 14; ++ip)
                {
                    for (int jp = 0; jp <= 3; ++jp)
                    {
                        int p_new = make_card(ip, jp);
                        bool flag = false;
                        for (int i = 0; i < 4; ++i)
                        {
                            if (p_new == p[i])
                            {
                                flag = true;
                                break;
                            }
                        }
                        if (flag)
                            continue;
                        p[4] = p_new;
                        if (c_new == p_new || best(c) < best(p))
                            win = min(win, -1);
                        else if (!(best(p) < best(c)))
                            win = min(win, 0);
                    }
                }
                
                Win = max(Win, win);
            }
        if (Win == 1)
            cout << "WoYaoYanPai" << '\n';
        else if (Win == -1)
            cout << "GeiWoCaPiXie" << '\n';
        else
            cout << "PaiMeiYouWenTi" << '\n';
    }
}








