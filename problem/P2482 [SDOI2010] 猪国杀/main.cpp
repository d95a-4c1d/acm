#include <cstdio>
#include <vector>
#include
//#include <string>

struct pig;
struct card;
struct card_event;
// 不明，反，主，类反
enum Flag{none, f, z, lf };

struct card_event
{
    card m_card;
    pig *subject;
    pig *object;
} event_stk[2000+5];
int evtop;

struct card
{
    char name;
    void use(pig *subject, pig *object);
} card_heap[2000+5];
int cardtop;

struct pig
{
    pig *next_pig;
    std::vector<pig>::iterator pos;
    int hp;
    Flag flag;
    char role;
    bool Z;
    std::queue<card> hand;
    pig(char r, std::vector<card> h)
    {
        role = r;
        hand = h;
        flag = none;
        hp = 4;
    }
    void on_round_execute(void);
    void on_card_event(card_event ev);
} all_pig;

std::vector<pig> pig_list;

void card::use(pig *subject, pig *object)
{
    event_stk[++evtop] = {*this, subject, object};
    for(auto i : pig_list) i.on_card_event(event_stk[evtop]);
    evtop--;
}

void pig::on_round_execute(void)
{
    hand.push_back(card_heap[cardtop++]);
    hand.push_back(card_heap[cardtop++]);

    for(auto i : hand)
    {
        switch (i.name)
        {
        case 'P':
            i.use(this, this);
            break;
        case 'K':
            if(role == 'M')
            {
                if(next_pig->flag == f || next_pig->flag == lf) i.use(this, next_pig);
            }
            else if(role == 'Z')
            {
                if(next_pig->flag == f) i.use(this, next_pig);
            }
            else
            {
                if(next_pig->flag == z) i.use(this, next_pig);
            }
            break;
        case 'F':
            if(role == 'M')
            {
                for(auto it = pos; it != pig_list.end(); it++)
                {
                    if(it->flag == f)
                    {
                        i.use(this, &(*it));
                        break;
                    }
                }
            }
            break;
        case 'N':
            i.use(this, &all_pig);
            break;
        case 'W':
            i.use(this, &all_pig);
            break;
        }
    }
}