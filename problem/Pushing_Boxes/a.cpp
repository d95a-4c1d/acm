#include <cstdio>
#include <cstring>
#include <assert.h>
#include <string>
#include <cmath>
#include <queue>
#include <list>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;

struct vec2
{
    int i, j;
    vec2 (int I, int J) : i(I), j(J) {}
    vec2 (void){}
    bool operator < (const vec2 &x)
    {
        if(i != x.i) return i < x.i;
        return j < x.j;
    }
    bool operator == (const vec2 &x)const{return i == x.i && j == x.j;}
    bool operator != (const vec2 &x)const{return !(*this == x);}
    int disto(const vec2 &x)const{return x.i - i + x.j - j;}
    vec2 operator +  (const vec2 &x)const{return {i + x.i, j + x.j};}
    vec2 operator += (const vec2 &x){return *this = *this + x;}
};

const int MAXR = 20 + 5;
const int MAXC = 20 + 5;
const long long INF = 0x3f3f3f3f3f3f3f3f;
const long long pushbox = 1e9;
const char ch[5] = "nswe";
const vec2 offset[4] = {{-1, 0},{+1, 0},{0, -1},{0, +1}};
enum {n, s, w, e};

namespace solution
{
    int R, C;
    char m_mp[MAXR][MAXC];
    bool tb[MAXR][MAXC][MAXR][MAXC];
    vec2 S, B, T;
    
    char mp(vec2 pos)
    {
        if( pos.i < 1 ||
            pos.j < 1 ||
            pos.i > R ||
            pos.j > C) return '#';
        return m_mp[pos.i][pos.j];
    }

    struct state
    {
        vec2 m, b;
        long long dis;
        string ray;
        state(vec2 M, vec2 B, long long d, string r) : m(M), b(B), dis(d), ray(r){}
        state(void){}
        bool valid(void){return mp(m) != '#' && mp(b) != '#';}
        bool reach(void){return b == T;}
        bool &vis(void)
        {
            bool &res = tb[m.i][m.j][b.i][b.j];
            return res;
        }
        state move(int dir) const
        {
            state res = state(m + offset[dir], b, dis + 1, ray);
            if(res.m != res.b) res.ray += ch[dir];
            else res.b += offset[dir], res.ray += ch[dir] - 32, res.dis += pushbox;
            return res;
        }
        state &operator = (const state &x)
        {
            m = x.m, b = x.b, dis = x.dis, ray = x.ray;
            return *this;
        }
        bool operator < (const state x) const {return dis < x.dis;}
        bool operator > (const state x) const {return dis > x.dis;}
    };
    // #define USE_HEAP
    #ifndef USE_HEAP
    state BFS(void)
    {
        list<state> q1, q2;
        list<state> bak1, bak2;
        memset(tb, false, sizeof tb);
        q1.push_back(state(S, B, 0, ""));
        state ans = {T, T, INF, ""};
        while(!q1.empty() || !q2.empty())
        {
            state u;
            if(q1.empty()) swap(q1, q2);
            u = q1.front(), q1.pop_front();
            if(u.vis()) continue;
            u.vis() = true;
            if(u.reach()) ans = min(ans, u);
            bak1 = q1, bak2 = q2;
            rep(dir, n, e)
            {
                state v = u.move(dir);
                if(!v.valid()) continue;
                if(v.dis - u.dis < pushbox) q1.push_back(v);
                else q2.push_back(v);
            }
        }
        return ans;
    }
    #endif
    #ifdef USE_HEAP
    state BFS(void)
    {
        priority_queue<
            state,
            vector<state>,
            greater<state>
        > q;
        memset(tb, false, sizeof tb);
        q.push(state(S, B, 0, ""));
        state ans = state(T, T, INF, "");
        while(!q.empty())
        {
            auto u = q.top();
            q.pop();
            if(!u.valid() || u.vis()) continue;
            u.vis() = true;
            if(u.reach())
            {
                ans = u;
                break;
            }
            rep(dir, n, e)
            {
                state v = u.move(dir);
                if(v.valid()) q.push(v);
            }
        }
        return ans;
    }
    #endif

    void read_map(void)
    {
        rep(i, 1, R) scanf("%s", m_mp[i] + 1);
        rep(i, 1, R) rep(j, 1, C)
        {
            if(m_mp[i][j] == 'S') S = {i, j},  m_mp[i][j] = '.';
            if(m_mp[i][j] == 'B') B = {i, j},  m_mp[i][j] = '.';
            if(m_mp[i][j] == 'T') T = {i, j},  m_mp[i][j] = '.';
        }
    }

    void solve(int r, int c)
    {
        static int T;
        R = r, C = c;
        // printf("Maze #%d\n", ++T);
        state ans = (read_map(), BFS());
        if(ans.dis == INF) puts("Impossible.\n");
        else printf("%s\n\n", ans.ray.c_str());
    }
} using solution::solve;

int main(void)
{
    int R, C;
    while(scanf("%d%d", &R, &C), R || C) solve(R, C);
    return 0;
}