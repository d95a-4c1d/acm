#pragma once
#include <algorithm>
#include <vector>
using namespace std;

using ll = long long;

struct Point
{
    ll x, y;

    friend Point operator-(Point a, Point b) { return {a.x - b.x, a.y - b.y}; }
    friend bool operator==(Point a, Point b) { return a.x == b.x && a.y == b.y; }
    friend bool operator<(Point a, Point b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
};

ll cross(Point a, Point b)
{
    return a.x * b.y - a.y * b.x;
}

ll cross(Point o, Point a, Point b)
{
    return cross(a - o, b - o);
}

vector<Point> convex_hull(vector<Point> p)
{
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 1)
        return p;

    vector<Point> hull;
    for (Point x : p)
    {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull.back(), x) <= 0)
            hull.pop_back();
        hull.push_back(x);
    }
    int lower = hull.size();
    for (int i = (int)p.size() - 2; i >= 0; --i)
    {
        while ((int)hull.size() > lower && cross(hull[hull.size() - 2], hull.back(), p[i]) <= 0)
            hull.pop_back();
        hull.push_back(p[i]);
    }
    hull.pop_back();
    return hull;
}
