#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

struct vec2
{
    double x, y;
    double dot(const vec2 &rhs) const
    {
        return x * rhs.x + y * rhs.y;
    }
    friend vec2 operator+(const vec2 &a, const vec2 &b)
    {
        return vec2{a.x + b.x, a.y + b.y};
    }
};

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int x1, y1, x2, y2, x3, y3, x4, y4;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
        vec2 a{x1, y1}, b(x2, y2), c(x3, y3), d(x4, y4);
        double ans = 
            (2 * (a.dot(a) + a.dot(b) + b.dot(b) + c.dot(c) + c.dot(d) + d.dot(d))
            - 3 * (a + b).dot(c + d)) / 6;
        cout << fixed << setprecision(10) << ans << '\n';
    }
}