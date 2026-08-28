#include <iostream>
#include <vector>
using namespace std;

struct LLL
{
    vector<unsigned> a;
    int sign;

    const LLL operator - (void) const
    {
        return LLL{a, -sign};
    }

    const LLL operator + (const LLL &rhs) const
    {
        if (sign * rhs.sign < 0)
        {
            ;
        }
    }


    LLL(int x) : a(1, x) {}
    LLL(void) : LLL(0) {}
};