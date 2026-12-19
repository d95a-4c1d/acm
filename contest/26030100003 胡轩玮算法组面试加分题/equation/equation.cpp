#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Term
{
    long long v;
    bool isX;
};

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int n;
    cin >> n;

    vector<string> tok;
    vector<char> ops;
    string s;
    while (cin >> s)
    {
        if (s == "+" || s == "-" || s == "=")
            ops.push_back(s[0]);
        else
            tok.push_back(s);
    }

    vector<Term> T(n + 1);
    int p = 0;
    for (int i = 1; i <= n; ++i)
    {
        T[i].v = stoll(tok[p++]);
        if (p < (int)tok.size() && tok[p] == "x")
            T[i].isX = true, ++p;
        else
            T[i].isX = false;
    }

    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
        {
            if (ops[i - 2] == '=')
                cout << '=';
            else if (ops[i - 2] == '+')
            {
                if (T[i].v >= 0)
                    cout << '+';
            }
            else if (T[i].v < 0)
                cout << '+';
            else
                cout << '-';
        }

        long long v = T[i].v;
        if (i > 1 && ops[i - 2] == '-' && v < 0)
            v = -v;
        if (T[i].isX)
        {
            if (v == 1)
                cout << 'x';
            else if (v == -1)
                cout << "-x";
            else
                cout << v << 'x';
        }
        else
            cout << v;
    }

    long long A = 0, B = 0;
    int sgn = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long v = T[i].v;
        if (T[i].isX)
            A += sgn * v;
        else
            B += sgn * v;
        if (i < n)
        {
            if (ops[i - 1] == '-')
                sgn = -sgn;
            else if (ops[i - 1] == '=')
                sgn = -1;
        }
    }

    cout << '\n';
    long long P = -B, Q = A;
    if (P == 0)
    {
        cout << "0\n";
        return 0;
    }
    if (Q < 0)
        P = -P, Q = -Q;
    long long g = __gcd(abs(P), Q);
    P /= g, Q /= g;
    if (Q == 1)
        cout << P << '\n';
    else
        cout << P << '/' << Q << '\n';
}