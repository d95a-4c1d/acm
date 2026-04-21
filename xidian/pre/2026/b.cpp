#include <iostream>
#include <vector>
using namespace std;

struct vec2i
{
    int x, y;
    #define x1 lhs.x
    #define y1 lhs.y
    #define x2 rhs.x
    #define y2 rhs.y
    friend vec2i operator-(const vec2i &lhs, const vec2i &rhs)
    {
        return vec2i{x1 - x2, y1 - y2};
    }
    friend int operator^(const vec2i &lhs, const vec2i &rhs)
    {
        return x1 * y2 - x2 * y1;
    }
    #undef x1
    #undef y1
    #undef x2
    #undef y2
};

bool ok(vec2i a, vec2i b, vec2i c)
{
    return ((b - a) ^ (c - a)) != 0;
}

int main(void)
{
    int n;
    cin >> n;
    vector<vec2i> ps(n);
    for (auto &v : ps)
        cin >> v.x >> v.y;

    int cnt = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k =  j + 1; k < n; ++k)
                cnt += ok(ps[i], ps[j], ps[k]);
    
    return cout << cnt << endl, 0;
}