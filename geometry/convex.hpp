#include "vec2.hpp"
#include <vector>
#include <algorithm>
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

// 凸多边形
struct convex_polygon
{
    std::vector<vec2> ps;

    convex_polygon(const convex_hull &hull)
    {
        ps[0] = hull.origin;
        for (int i = 1; i < hull.evs.size(); ++i)
            ps[i] = ps[i - 1] + hull.evs[i - 1];
    }

    bool contain(vec2 p) const
    {
        p -= ps[0];
        auto cmp = [](auto a, auto b) {
            return ;
        };
    }
};