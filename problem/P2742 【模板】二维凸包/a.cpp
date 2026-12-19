#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

using dbl = double;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct vec2 {
    dbl x, y;

    friend vec2 operator+(vec2 u, vec2 v) {
        return vec2{u.x + v.x, u.y + v.y};
    }

    friend vec2 operator-(vec2 u, vec2 v) {
        return vec2{u.x - v.x, u.y - v.y};
    }

    dbl crs(vec2 a) const {
        return x * a.y - y * a.x;
    }

    dbl crs(vec2 a, vec2 b) const {
        return (a - *this).crs(b - *this);
    }

    dbl mod2(void) {
        return x * x + y * y;
    }
};

const dbl eps = 1e-9;

bool near(dbl a, dbl b) {
    return abs(a - b) < eps;
}

struct CmpAng {
    const vec2 O;
    bool operator()(vec2 u, vec2 v) {
        if (1)
            return O.crs(u, v) > 0;
        dbl ocrs = O.crs(u, v);
        if (abs(ocrs) > eps)
            return ocrs > 0;
        return (u - O).mod2() < (v - O).mod2();
    }
};

struct CmpXY {
    bool operator()(vec2 u, vec2 v) {
        if (!near(u.x, v.x))
            return u.x < v.x;
        return u.y < v.y;
    }
};

V<vec2> get_convex(V<vec2> vs) {
    sort(vs.begin(), vs.end(), CmpXY{});
    auto O = vs.front();
    sort(vs.begin(), vs.end(), CmpAng{O});

}