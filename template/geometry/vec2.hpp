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