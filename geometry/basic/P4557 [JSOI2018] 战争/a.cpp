#include <cmath>
#include <vector>
#include <utility>
#include <iterator>
#include <algorithm>
#include <functional>

#include <cmath>

using T = long long;

// 二维向量
struct vec2
{
    T x, y;

    const vec2 operator+(const vec2 &rhs) const { return vec2{x + rhs.x, y + rhs.y}; }
    const vec2 operator-(void) const { return vec2{-x, -y}; }
    const vec2 operator-(const vec2 &rhs) const { return *this + -rhs; }
    const bool operator==(const vec2 &rhs) const { return x == rhs.x && y == rhs.y; }
    const bool operator<(const vec2 &rhs) const { return x != rhs.x ? x < rhs.x : y < rhs.y; }
    T mod(void) const { return hypot(x, y); }
    vec2& operator+=(const vec2 &rhs) { return *this = *this + rhs; }
    vec2& operator-=(const vec2 &rhs) { return *this = *this - rhs; }
};

T dot(const vec2 &a, const vec2 &b) { return a.x * b.x + a.y * b.y; }
T cross(const vec2 &a, const vec2 &b) { return a.x * b.y - b.x * a.y; }

// const double EPS = 1e-9;

// 检查这个计算凸包的代码的正确性

// 下凸壳
struct convex
{
    vec2 origin;
    std::vector<vec2> evs;

    convex() = default;

    // 从一个已经按照x坐标为第一关键字，y坐标为第二关键字排好序的点序列中提取下凸壳
    template <typename ForwardIt>
    convex(ForwardIt begin, ForwardIt end) : origin()
    {
        if (begin == end)
            return;
        origin = *begin;
        for (auto it = std::next(begin), prv = begin; it != end; ++it, ++prv)
        {
            auto curr = *it - *prv;
            while (!evs.empty() && cross(evs.back(), curr) <= 0)
                curr += evs.back(), evs.pop_back();
            evs.push_back(curr);
        }
    }

    bool contain(vec2 p) const
    {
        p -= origin;
        if (evs.empty())
            return origin == p;
        for (const vec2 &v : evs)
        {
            if (cross(v, p) < 0)
                return false;
            p -= v;
        }
        return true;
    }

    friend const convex operator+(const convex &lhs, const convex &rhs)
    {
        convex ans;
        ans.origin = lhs.origin + rhs.origin;
        ans.evs.resize(lhs.evs.size() + rhs.evs.size());
        std::merge(lhs.evs.begin(), lhs.evs.end(), rhs.evs.begin(), rhs.evs.end(), ans.evs.begin(), 
            [](const vec2 &a, const vec2 &b) { return cross(a, b) > 0; });
        return ans;
    }
};

// 凸包
struct convex_hull : convex
{
    convex_hull() = default;

    convex_hull(std::vector<vec2> ps)
    {
        sort(ps.begin(), ps.end());
        origin = ps.front();
        convex down(ps.cbegin(), ps.cend()), up(ps.crbegin(), ps.crend());
        evs.reserve(down.evs.size() + up.evs.size());
        evs.insert(evs.end(), down.evs.begin(), down.evs.end());
        evs.insert(evs.end(), up.evs.begin(), up.evs.end());
    }
};



/*
// in class convex:

    class iterator
    {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type        = vec2;
        using difference_type   = std::ptrdiff_t;
        using pointer           = const vec2*;
        using reference         = const vec2&;

        iterator() : m_convex(nullptr), curr(), it() {}

        reference operator*() const { return curr; }
        pointer   operator->() const { return &curr; }

        iterator& operator++()
        {
            if (it == m_convex->evs.cend())
                m_convex = nullptr;
            else
                curr += *it++;
            return *this;
        }

        iterator operator++(int)
        {
            iterator tmp = *this;
            return ++(*this), tmp;
        }

        friend bool operator==(const iterator& a, const iterator& b)
        {
            return a.m_convex == b.m_convex && a.it == b.it;
        }

        friend bool operator!=(const iterator& a, const iterator& b)
        {
            return !(a == b);
        }

    private:
        const convex *m_convex;
        vec2 curr;
        std::vector<vec2>::const_iterator it; // 下一次自增时用到的向量

        iterator(const convex *pconvex, std::vector<vec2>::const_iterator begin)
            : m_convex(pconvex), curr(pconvex->origin), it(begin) {}

        friend class convex;
    };

    iterator begin(void) const
    {
        return iterator(this, evs.cbegin());
    }

    iterator end(void) const
    {
        return iterator(nullptr, evs.cend());
    }

*/
#include <iostream>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n, m, q;
    cin >> n >> m >> q;
    vector<vec2> aps(n), bps(m);

    for (auto &[x, y] : aps)
        cin >> x >> y;
    for (auto &[x, y] : bps)
        cin >> x >> y, x = -x, y = -y;

    auto M = convex_hull(aps) + convex_hull(bps);
    while (q--)
    {
        vec2 d;
        cin >> d.x >> d.y;
        cout << M.contain(d) << '\n';
    }
    
    // vec2 curr = M.origin;
    // for (const vec2 &v : M.evs)
    //     printf("%d, %d\n", curr.x, curr.y), curr += v;
    return 0;
}