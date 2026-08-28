#include <iostream>
#include <vector>
using namespace std;

const int P = 1e9 + 7;

struct modint
{
    unsigned x;

    modint(int X)
    {
        while (X < 0)
            X += P;
        x = X;
    }

    modint operator +(const modint &rhs) const
    {
        return (1ll * x + rhs.x) % P;
    }

    modint operator -(const modint &rhs) const
    {
        return (1ll * x - rhs.x) % P;
    }

    modint operator *(const modint &rhs) const
    {
        return (1ll * x * rhs.x) % P;
    }
};

int main(void)
{
    int T;
    cin >> T;

    while (T--)
    {
        int n;
        cin >> n;

        vector<int> A(n + 1), L(n + 1), R(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> A[i] >> L[i] >> R[i];

        vector<modint> ping(1 << 10), pong(1 << 10);
        
        for (int j = 0; j < A[1]; ++j)
            ping[j] = j + 1;

        swap(ping, pong);

        for (int i = 1; i <= (n - 1) / 2; ++i, swap(ping, pong))
            for (int j = 0; j <= A[2 * i + 1]; ++j)
                for (int d = L[2 * i]; d <= R[2 * i]; ++d)
                    ping[j] = ping[j - 1] + pong[A[2 * i - (d ^ j)]] + pong[A[2 * i + (d ^ j)]];

        cout << (pong[A[2 * ((n - 1) / 2) + 1]] * (n % 2 == 0 ? A[n] : modint(1))).x << '\n';
    }
}