#include <cstdlib>
#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <string>
#include <algorithm>
using namespace std;

enum 牌
{
    桃, 杀, 闪,
    决斗, 南猪入侵, 万箭齐发, 无懈可击,
    猪哥连弩
};

enum 身份
{
    未知,
    主猪,
    忠猪,
    反猪,
    类反猪
};
enum 行为
{
    无,
    献殷勤,
    表敌意
};

map<string, 牌> str2牌 = {
    {"P", 桃},
    {"K", 杀},
    {"D", 闪},
    {"F", 决斗},
    {"N", 南猪入侵},
    {"W", 万箭齐发},
    {"J", 无懈可击},
    {"Z", 猪哥连弩}
};


struct 猪_t
{
    猪_t *上家, *下家, *永久下家;

    int 体力;
    list<牌> 手牌;
    身份 表观身份;
    bool 已装备猪哥连弩;

    void 使用(list<牌>::iterator it);
    void 使用(list<牌>::iterator it, 猪_t *目标);
    void 进行表敌意(猪_t *目标);
    void 进行献殷勤(猪_t *目标);
    bool 尝试打出(牌 c);
    void 受伤(猪_t *凶手);
    void 摸牌(int 数量);
    void 出牌阶段(void);
    static bool 无懈可击询问(猪_t *来源, 猪_t *目标, 行为 目的);
    
    virtual bool 考虑出牌(list<牌>::iterator it, int &出杀计数);
    virtual bool 决斗决策(猪_t *对手);
    
    virtual bool 敌意(猪_t *对象) = 0;
    virtual bool 殷勤(猪_t *对象) = 0;
    virtual void 被杀(猪_t *凶手) = 0;

    猪_t(void)
    : 上家(nullptr), 下家(nullptr), 永久下家(nullptr)
    , 体力(4)
    , 表观身份(未知)
    , 已装备猪哥连弩(false)
    {
        for (int i = 0; i< 4; ++i)
        {
            string s;
            cin >> s;
            手牌.push_back(str2牌[s]);
        }
    }

    virtual ~猪_t() {}
};

struct 主猪_t : 猪_t
{
    virtual bool 敌意(猪_t *对象) override;
    virtual bool 殷勤(猪_t *对象) override;
    virtual void 被杀(猪_t *凶手) override;

    主猪_t(void)
    : 猪_t()
    {
        表观身份 = 主猪;
    }
};

struct 忠猪_t : 猪_t
{
    virtual bool 敌意(猪_t *对象) override;
    virtual bool 殷勤(猪_t *对象) override;
    virtual void 被杀(猪_t *凶手) override;
    virtual bool 决斗决策(猪_t *对手) override;
};

struct 反猪_t : 猪_t
{
    virtual bool 考虑出牌(list<牌>::iterator it, int &出杀计数) override;
    virtual bool 敌意(猪_t *对象) override;
    virtual bool 殷勤(猪_t *对象) override;
    virtual void 被杀(猪_t *凶手) override;
};


int 反猪数量;
list<牌> 牌堆;
vector<猪_t*> 玩家;


void game_over(string win)
{
    cout << win << endl;
    for (猪_t *p = 玩家[0]; ; p = p->永久下家)
    {
        if (p->体力 < 1)
            cout << "DEAD" << endl;
        else
        {
            for (牌 c : p->手牌)
                cout << "PKDFNWJZ"[c] << ' ';
            cout << endl;
        }
        
        if (p->下家 == 玩家[0])
            break;
    }
    for (猪_t *p : 玩家)
        delete p;
    exit(0);
}

int main(void)
{
    int n, m;
    cin >> n >> m;
    玩家.resize(n);
    for (int i = 0; i < n; ++i)
    {
        string type;
        cin >> type;
        if (type == "MP")
            玩家[i] = new 主猪_t();
        else if (type == "ZP")
            玩家[i] = new 忠猪_t();
        else if (type == "FP")
            玩家[i] = new 反猪_t();
    }

    for (int i = 0; i < n - 1; ++i)
        玩家[i]->下家 = 玩家[i + 1];
    玩家.back()->下家 = 玩家.front();

    for (猪_t *p : 玩家)
        p->永久下家 = p->下家;

    for (int i = 1; i < n; ++i)
        玩家[i]->上家 = 玩家[i - 1];
    玩家.front()->上家 = 玩家.back();

    while (m--)
    {
        string s;
        cin >> s;
        牌堆.push_back(str2牌[s]);
    }

    for (猪_t *p = 玩家.front(); ; p = p->下家)
        p->摸牌(2), p->出牌阶段();
}


void 猪_t::使用(list<牌>::iterator it)
{
    switch (*it)
    {
    case 桃:
        体力 = min(体力 + 1, 4);
        break;

    #define 南猪万箭(X) for (猪_t *p = 下家; ; p = p->下家)\
        {\
            if (!无懈可击询问(this, p, 无) && !p->尝试打出(X))\
            {\
                p->受伤(this);\
                if (p->表观身份 == 主猪 && 表观身份 == 未知)\
                    表观身份 = 类反猪;\
            }\
            if (p->下家 == this)\
                break;\
        }
    
    case 南猪入侵:
        南猪万箭(杀);
        break;
    
    case 万箭齐发:
        南猪万箭(闪);
        break;
    
    #undef 南猪万箭
    
    case 猪哥连弩:
        已装备猪哥连弩 = true;
        break;
    }

    手牌.erase(it);
}

void 猪_t::使用(list<牌>::iterator it, 猪_t *目标)
{
    switch (*it)
    {
    case 杀:
        进行表敌意(目标);
        if (!目标->尝试打出(闪))
            目标->受伤(this);
        break;
    
    case 决斗:
        if (!无懈可击询问(this, 目标, 表敌意))
            for (;;)
            {
                if (!(目标->决斗决策(this) && 目标->尝试打出(杀)))
                {
                    目标->受伤(this);
                    break;
                }
                if (!(决斗决策(目标) && 目标->尝试打出(杀)))
                {
                    受伤(目标);
                    break;
                }
            }
        break;
    
    default:
        return;
    }

    手牌.erase(it);
}

void 猪_t::进行表敌意(猪_t *目标)
{
    身份 映射[5] = {未知, 反猪, 反猪, 忠猪, 未知};
    if (表观身份 == 未知)
        表观身份 = 映射[目标->表观身份];
}

void 猪_t::进行献殷勤(猪_t *目标)
{
    身份 映射[5] = {未知, 忠猪, 忠猪, 反猪, 未知};
    if (表观身份 == 未知)
        表观身份 = 映射[目标->表观身份];
}

bool 猪_t::尝试打出(牌 c)
{
    auto it = find(手牌.begin(), 手牌.end(), c);
    if (it != 手牌.end())
        return 手牌.erase(it), true;

    return false;
}

void 猪_t::出牌阶段(void)
{
    int 出杀计数 = 0;
    bool 出过 = false;
    do
        for (auto it = 手牌.begin(); !出过 && it != 手牌.end(); ++it)
            出过 = 考虑出牌(it, 出杀计数);
    while(出过);
}

void 猪_t::受伤(猪_t *凶手)
{
    --体力;
    while (体力 < 1)
        if (!尝试打出(桃))
            被杀(凶手);
        else
            ++体力;
}

void 猪_t::摸牌(int 数量)
{
    while (数量--)
    {
        手牌.push_back(牌堆.front());
        if (牌堆.size() > 1)
        牌堆.pop_front();
    }
}

bool 猪_t::考虑出牌(list<牌>::iterator it, int &出杀计数)
{
    if ((*it == 桃 && 体力 < 4) || *it == 南猪入侵 || *it == 万箭齐发 || *it == 猪哥连弩)
        return 使用(it), true;
    if (*it == 杀 && (出杀计数 < 1 || 已装备猪哥连弩) && 敌意(下家))
        return 使用(it, 下家), ++出杀计数, true;
    if (*it == 决斗)
        for (猪_t *p = 下家; p != this; p = p->下家)
            if (敌意(p))
                return 使用(it, p), true;
    return false;
}

bool 猪_t::决斗决策(猪_t *对手)
{
    return true;
}

bool 猪_t::无懈可击询问(猪_t *来源, 猪_t *目标, 行为 目的)
{
    if (目的 == 表敌意)
        来源->进行表敌意(目标);
    if (目的 == 献殷勤)
        来源->进行献殷勤(目标);
    for (猪_t *p = 来源; ;p = p->下家)
    {
        if (目的 != 献殷勤 && p->殷勤(目标) && p->尝试打出(无懈可击) && !无懈可击询问(p, 目标, 献殷勤))
                return true;
        if (目的 == 献殷勤 && p->敌意(来源) && p->尝试打出(无懈可击) && !无懈可击询问(p, 目标, 表敌意))
                return true;
        if (p->下家 == 来源)
                break;
    }

    return false;
}

bool 主猪_t::敌意(猪_t *对象)
{
    return 对象->表观身份 == 反猪 || 对象->表观身份 == 类反猪;
}

bool 主猪_t::殷勤(猪_t *对象)
{
    return 对象->表观身份 == 忠猪 || 对象->表观身份 == 主猪;
}

void 主猪_t::被杀(猪_t *凶手)
{
    game_over("FP");
}

bool 忠猪_t::敌意(猪_t *对象)
{
    return 对象->表观身份 == 反猪;
}

bool 忠猪_t::殷勤(猪_t *对象)
{
    return 对象->表观身份 == 主猪 || 对象->表观身份 == 忠猪;
}

void 忠猪_t::被杀(猪_t *凶手)
{
    if (凶手->表观身份 == 主猪)
        凶手->手牌.clear(), 凶手->已装备猪哥连弩 = false;
    
    下家->上家 = 上家, 上家->下家 = 下家;
}

bool 忠猪_t::决斗决策(猪_t *对手)
{
    return 对手->表观身份 != 主猪;
}

bool 反猪_t::考虑出牌(list<牌>::iterator it, int &出杀计数)
{
    if ((*it == 桃 && 体力 < 4) || *it == 南猪入侵 || *it == 万箭齐发 || *it == 猪哥连弩)
        return 使用(it), true;
    if (*it == 杀 && (出杀计数 < 1 || 已装备猪哥连弩) && 敌意(下家))
        return 使用(it, 下家), ++出杀计数, true;
    if (*it == 决斗)
    {
        for (猪_t *p = 下家; p != this; p = p->下家)
            if (p->表观身份 == 主猪)
                return 使用(it, p), true;
        
        for (猪_t *p = 下家; p != this; p = p->下家)
            if (敌意(p))
                return 使用(it, p), true;
    }
    return false;
}

bool 反猪_t::敌意(猪_t *对象)
{
    return 对象->表观身份 == 主猪 || 对象->表观身份 == 忠猪;
}

bool 反猪_t::殷勤(猪_t *对象)
{
    return 对象->表观身份 == 反猪;
}

void 反猪_t::被杀(猪_t *凶手)
{
    if (--反猪数量 < 1)
        game_over("MP");
    
    凶手->摸牌(3);
    下家->上家 = 上家, 上家->下家 = 下家;
}