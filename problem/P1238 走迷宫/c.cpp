#include <assert.h>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <list>
#include <tuple>
#include <vector>
#include <algorithm>
#include <functional>
// #define DBG
#define MPDBG
// #define MVDBG
// #define ATKDBG
using namespace std;
using namespace std::placeholders;

const int MAXN = 10;
const int MAXM = 10;
const double eps = 1e-4;

int timer;
int n, m, s, d, r, t;

struct Scn;  // 地图
struct Cke;  // 蛋糕
struct Ant;  // 蚂蚁
struct Nst;  // 巢穴
struct Twl;  // 激光塔
struct vec2; // 二维向量
bool gameover;

template<typename T>
bool checklist(list<T> lst)
{
    T pre = lst.front();
    for(auto it = lst.begin(); ++it != lst.end(); ++it)
        if(pre.age < it->age) return false;
    return true;
}

struct vec2
{
    int x, y;

    vec2 operator+(const vec2 &a) const
    {
        return {x + a.x, y + a.y};
    }

    vec2 operator-(const vec2 &a) const
    {
        return {x - a.x, y - a.y};
    }

    double operator*(const vec2 &a) const
    {
        return x * a.x + y * a.y;
    }

    bool operator<(const vec2 &a) const
    {
        if(x != a.x) return x < a.x;
        return y < a.y;
    }

    bool operator==(const vec2 &a) const
    {
        return !(*this < a) && !(a < *this);
    }

    bool operator!=(const vec2 &a) const
    {
        return !(*this == a);
    }

    vec2 rtl(void);
    vec2 rtr(void);
}; // x: down, y: right
const vec2 E{0, 1}, S{1, 0}, W{0, -1}, N{-1, 0};

vec2 vec2::rtl(void)
{
    if(*this == E) return N;
    if(*this == S) return E;
    if(*this == W) return S;
    if(*this == N) return W;
    return vec2{0, 0};
}

vec2 vec2::rtr(void)
{
    if(*this == E) return S;
    if(*this == S) return W;
    if(*this == W) return N;
    if(*this == N) return E;
    return vec2{0, 0};
}

enum type
{
    // reachable
    _air,
    // unreachable
    _ant, _twl, _blk
};

struct Cke
{
    vec2 pos;
    Cke(void) : pos(vec2{n, m}) {}
};

struct Scn
{
    int n, m;
    type mp[MAXN][MAXM];
    int p[MAXN][MAXM];

    Cke *cke;
    Nst *nst;
    list<Ant> ants;
    list<Twl> twls;

    Scn(void);
    Scn(int N, int M);
    type at(const vec2 &pos);
    void set(const vec2 &pos, type typ);
    int &phr(vec2 pos);
    void update(void);
    void print(void);
} scn;

struct Ant
{
    const int hplimit;
    int hp, age, level;
    vec2 pos, lst_pos;
    bool target;

    bool reachable(const vec2 &p)
    {
        return scn.at(p) == _air && p != lst_pos;
    }
    Ant(int _hplimit, int _hp, int _age, int _level, vec2 _pos, bool _target) :
        hplimit(_hplimit), hp(_hp), age(_age), level(_level), pos(_pos), lst_pos(_pos), target(_target){}
    void move_begin(void);
    void move(void);
    void move_end(void);
    void move_check(void);
};

struct Twl
{
    vec2 pos, target;
    int d, r;
    Twl(vec2 _pos, int _d, int _r) : pos(_pos), target(vec2{-1, -1}), d(_d), r(_r) {}
    void attack_begin(void);
    void attack(void);
};

struct Nst
{
    vec2 pos;
    int antcnt;
    Nst(void);
    void produce(void);
};

void Lsr(const vec2 &begin, const vec2 &end, int d);


/////////////////////////////////////////////////
/////////////////////  MAIN  ////////////////////
/////////////////////////////////////////////////

int main(void)
{
    scanf("%d%d", &n, &m);
    scn = Scn(n, m);
    scanf("%d%d%d", &s, &d, &r);
    for(int i = 0; i < s; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        scn.twls.push_back(Twl(vec2{x, y}, d, r));
        scn.set(vec2{x, y}, _twl);
    }
    timer = 1;
    scanf("%d", &t), gameover = false;
    while(true)
    {
#ifdef DBG
        printf("#%d\n", timer);
#endif
        scn.nst->produce();
        for(auto &i : scn.ants) i.move_begin();
        for(auto &i : scn.ants) i.move();
        for(auto &i : scn.ants) i.move_end();
        for(auto &i : scn.twls) i.attack_begin();
        for(auto &i : scn.twls) i.attack();
        for(auto &i : scn.ants) i.move_check();
        // assert(checklist(scn.ants));
        if(!gameover) for(auto &i : scn.ants) ++i.age;
        else break;
        if(timer < t)
        {
            scn.update();
            ++timer;
        }
        else break;
        // if(gameover) printf("Game over after %d seconds\n", timer - 1);
        // else printf("The game is going on\n");
        // printf("%d\n", (int)scn.ants.size());
        // for(const auto &i : scn.ants)
        //     printf("%d %d %d %d %d\n", i.age, i.level, i.hp, i.pos.x, i.pos.y);
#ifdef DBG
        printf("#%d\n", timer);
        scn.print();
#endif
    }
    if(gameover) printf("Game over after %d seconds\n", timer);
    else printf("The game is going on\n");
    printf("%d\n", (int)scn.ants.size());
    for(const auto &i : scn.ants)
        printf("%d %d %d %d %d\n", i.age, i.level, i.hp, i.pos.x, i.pos.y);
    return 0;
}

double dis(const vec2 &a)
{
    int dx = a.x;
    int dy = a.y;
    return sqrt(dx * dx + dy * dy);
}
double dis(const vec2 &a, const vec2 &b)
{
    return dis(b - a);
}
double dis2(const vec2 &a)
{
    int dx = a.x;
    int dy = a.y;
    return (dx * dx + dy * dy);
}

Scn::Scn(void){}

Scn::Scn(int N, int M) : n(N), m(M)
{
    memset(mp, 0, sizeof mp);
    memset(p, 0, sizeof p);
    cke = new Cke();
    nst = new Nst();
    ants.clear();
    twls.clear();
}

type Scn::at(const vec2 &pos)
{
    if(
        pos.x >= 0 &&
        pos.x <= n &&
        pos.y >= 0 &&
        pos.y <= m
    ) return ref(mp[pos.x][pos.y]);
    else return _blk;
}

void Scn::set(const vec2 &pos, type typ)
{
    if(
        pos.x >= 0 &&
        pos.x <= n &&
        pos.y >= 0 &&
        pos.y <= m
    ) mp[pos.x][pos.y] = typ;
}

int &Scn::phr(vec2 pos)
{
    if(
        pos.x < 0 ||
        pos.x > n ||
        pos.y < 0 ||
        pos.y > m
    ) return ref(p[9][9]);
    return ref(p[pos.x][pos.y]);
}

void Scn::update(void)
{
    // printf("Update\n");
    for(int x = 0; x <= n; ++x)
        for(int y = 0; y <= m; ++y)
            if(p[x][y] > 0) --p[x][y];
}

void Scn::print(void)
{
    // putchar(' ');
    // for(int i = 0; i <= m; ++i) printf("%d", i);
    // printf("\n");
    for(int i = 0; i <= n; ++i)
    {
        // putchar('0' + i);
        for(int j = 0; j <= m; ++j)
        {
            switch (mp[i][j])
            {
            case _air:
                putchar('.');
                break;
            case _ant:
                // for(const auto it : ants)
                //     if(it.pos == vec2{i, j} && it.target)
                //         putchar('@'), flag = true;
                // if(!flag)
                    putchar('*');
                break;
            case _twl:
                putchar('*');
                break;
            case _blk:
                putchar('E');
                break;
            }
        }
        putchar('\n');
    }
    
    for(int i = 0; i <= n; ++i)
    {
        for(int j = 0; j <= m; ++j)
            printf("%3d", p[i][j]);
        putchar('\n');
    }
}

void Ant::move_begin(void)
{
    scn.phr(pos) += target * 3 + 2;
}

void Ant::move(void)
{
    vec2 off = {0, 0}, tmpoff = E;
    int best = -1;
    for(int i = 0; i < 4; ++i, tmpoff = tmpoff.rtr())
        if(!reachable(pos + tmpoff)) continue;
        else if(scn.phr(pos + tmpoff) > best)
            best = scn.phr(pos + tmpoff), off = tmpoff;
    // if(cnt > 1)
    // {
    //     tmpoff = E;
    //     for(int i = 0; i < 4; ++i, tmpoff = tmpoff.rtr())
    //         if(reachable(pos + tmpoff)) break;
    //     off = tmpoff;
    // }
    if((age + 1) % 5 == 0)
    {
        #ifdef MVDBG
        printf("Ant (%d, %d) special-move.\n", pos.x, pos.y);
        #endif
        off = off.rtl();
        for(int i = 0; i < 4; ++i, off = off.rtl())
            if(reachable(pos + off)) break;
    }
    scn.set(pos, _air);
    lst_pos = pos;
    pos = pos + off;
    scn.set(pos, _ant);
    // printf("Moved to (%d, %d)\n", pos.x, pos.y);
}

void Ant::move_end(void)
{
    if(pos == scn.cke->pos)
    {
#ifdef DBG
        printf("Warning: Cake has been token!\n");
#endif
        target = true;
        hp += (int)(hplimit / 2.0);
        hp = min(hp, (int)hplimit);
        scn.cke->pos = vec2{-1, -1};
    }
}

void Ant::move_check(void)
{
    if(target && pos == scn.nst->pos)
        gameover = true;
}

void Twl::attack_begin(void)
{
    // printf("Attack\n");
    target = {-1, -1};
    double predis = 1e18;
    for(const auto &i : scn.ants)
    {
        if(dis(pos, i.pos) > (double)r + eps) continue;
        if(i.target)
        {
            target = i.pos;
            break;
        }
        if(dis(pos, i.pos) < predis - eps)
            target = i.pos, predis = dis(pos, i.pos);
    }
}

void Twl::attack(void)
{
    // printf("?\n");
    if(target != vec2{-1, -1})
        Lsr(pos, target, d);
}

void Lsr(const vec2 &begin, const vec2 &end, int d)
{
    vec2 v0 = end - begin;
    auto it = scn.ants.begin();
#ifdef ATKDBG
    printf("\nLsr from (%d, %d) to (%d, %d):\n", begin.x, begin.y, end.x, end.y);
#endif
    while(it != scn.ants.end())
    {
#ifdef ATKDBG
        printf("Checking ant (%d, %d)\n", it->pos.x, it->pos.y);
#endif
        vec2 v1 = it->pos - begin;
        // int tm = timer;
        // int bx = begin.x;
        // int by = begin.y;
        // int tx = it->pos.x;
        // int ty = it->pos.y;
        double l = v0 * v1 / dis(v0);
        double h = sqrt((dis2(v1) - l * l) + eps);
#ifdef ATKDBG
        printf("l: %lf, h: %lf\n", l, h);
#endif
        if(l > 0 && l < dis(v0) + eps && h < 0.5 + eps)
        {
            it->hp -= d;
#ifdef ATKDBG
            printf("Hit ant at (%d, %d), hp %d left\n", it->pos.x, it->pos.y, it->hp);
#endif
            if(it->hp < 0)
            {
                if(it->target) *scn.cke = Cke();
                scn.set(it->pos, _air);
                it = scn.ants.erase(it);
            }
            else ++it;
        }
        else ++it;
    }
}

Nst::Nst(void)
{
    pos = vec2{0, 0};
    antcnt = 0;
}

void Nst::produce(void)
{
    // printf("Produce\n");
    if(scn.ants.size() < 6 && scn.at(pos) == _air)
    {
        scn.set(pos, _ant), ++antcnt;
        int level = (antcnt - 1) / 6 + 1;
        int hplimit = (int)(4.0 * pow(1.1, level));
        scn.ants.push_back(Ant(hplimit, hplimit, 0, level, pos, false));
    }
}