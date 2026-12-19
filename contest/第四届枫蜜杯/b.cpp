#include <iostream>
#include <vector>
using namespace std;

bool f(bool A, bool B, bool C)
{
    bool U = A xor B;
    bool V = A xor (not C);
    bool Y = U and V;
    return Y;
}

int main(void)
{
    int n, m;
    cin >> n >> m;
    vector<bool> a(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int ai;
        cin >> ai;
        a[i] = ai;
    }
    for (int j = 1; j <= m; ++j)
    {
        int k;
        cin >> k;
        bool A = false;
        for (int i = 1; i <= k; ++i)
        {
            int s;
            cin >> s;
            A = A xor a[s];
        }
        cin >> k;
        bool B = false;
        for (int i = 1; i <= k; ++i)
        {
            int s;
            cin >> s;
            B = B xor a[s];
        }
        cin >> k;
        bool C = false;
        for (int i = 1; i <= k; ++i)
        {
            int s;
            cin >> s;
            C = C xor a[s];
        }
        bool Y = f(A, B, C);
        int p;
        cin >> p;
        if (Y == (bool)p)
            cout << "correct" << '\n';
        else
            cout << "wrong" << '\n';
    }
}