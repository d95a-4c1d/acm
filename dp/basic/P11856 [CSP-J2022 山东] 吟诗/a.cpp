#include <iostream>
using namespace std;

const int MODP = 998244353;

struct mod_t
{
    int val;

    mod_t operator + (const mod_t &rhs) const
    {
        return mod_t{(val + rhs.val) % MODP};
    }

    mod_t operator * (const mod_t &rhs) const
    {
        return mod_t{(int)(((long long)val * (long long)rhs.val) % (long long)MODP)};
    }
    
    mod_t &operator = (const int &rhs)
    {
        val = rhs % MODP;
    }

    mod_t(int x) : val(x) {}

    mod_t(void) {}
};

int N, X, Y, Z;

// i块
void dfs(int i, int j, int k)

int main(void)
{
    cin >> N >> X >> Y >> X;
}