#include <iostream>
#include <vector>
#include <cmath>
#include <vector>
#include <utility>
#include <iterator>
#include <algorithm>
#include <cmath>
#include <iomanip>

// 二维向量
struct vec2
{
    double x, y;

    const vec2 operator+(const vec2 &rhs) const
    {
        return vec2{x + rhs.x, y + rhs.y};
    }

    const vec2 operator-(void) const
    {
        return vec2{-x, -y};
    }

    const vec2 operator-(const vec2 &rhs) const
    {
        return *this + -rhs;
    }

    const bool operator==(const vec2 &rhs) const
    {
        return x == rhs.x && y == rhs.y;
    }

    const bool operator<(const vec2 &rhs) const
    {
        if (x != rhs.x)
            return x < rhs.x;
        return y < rhs.y;
    }

    double mod(void) const { return hypot(x, y); }
    
    vec2& operator+=(const vec2 &rhs)
    {
        return *this = *this + rhs;
    }

    vec2& operator-=(const vec2 &rhs)
    {
        return *this = *this - rhs;
    }
};

double dot(const vec2 &a, const vec2 &b)
{
    return a.x * b.x + a.y * b.y;
}

double cross(const vec2 &a, const vec2 &b)
{
    return a.x * b.y - b.x * a.y;
}

const double EPS = 1e-9;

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
            while (!evs.empty() && cross(evs.back(), curr) < EPS)
                curr += evs.back(), evs.pop_back();
            evs.push_back(curr);
        }
    }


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
};

// 凸包
struct convex_hull : convex
{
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

using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int n;
    cin >> n;
    vector<vec2> ps(n);
    for (auto &[x, y] : ps)
        cin >> x >> y;

    convex_hull hull(ps);
    double sum = 0;
    for (auto &it : hull.evs)
        sum += it.mod();
    cout << fixed << setprecision(2) << sum << endl;
    return 0;
}