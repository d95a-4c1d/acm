#include <iostream>
#include <string>
#include <algorithm>
#include <cassert>
#include <sstream>
#include <memory>
#include <cctype>
#include <set>
#include <map>
#include <numeric>
using namespace std;

template <long long P>
struct ModInt
{
    long long x;
    ModInt(const string &s) : x(0)
    {
        size_t i = s[0] == '+' || s[0] == '-';
        for (; i < s.size(); ++i)
            x = (x * 10 + s[i] - '0') % P;
        if (s[0] == '-' && x != 0)
            x = P - x;
    }

    ModInt(long long x_ = 0) : x(x_)
    {
        while (x < 0)
            x += P;
    }

    friend istream &operator>>(istream &in, ModInt &value)
    {
        string s;
        if (in >> s)
            value = ModInt(s);
        return in;
    }

    friend ostream &operator<<(ostream &out, const ModInt &value)
    {
        return out << value.x;
    }

    ModInt operator+(ModInt rhs) const
    {
        return (x + rhs.x) % P;
    }

    ModInt operator-(ModInt rhs) const
    {
        return (x - rhs.x + static_cast<long long>(P)) % static_cast<long long>(P);
    }

    ModInt operator*(ModInt rhs) const
    {
        return x * rhs.x % P;
    }

    friend bool operator==(const ModInt &, const ModInt &) = default;
};

using ll = ModInt<1000000007>;

struct SubExp
{
    unique_ptr<SubExp> ls = nullptr;
    unique_ptr<SubExp> rs = nullptr;
    char typ;
    int rank = 0;
    void set(char c)
    {
        typ = c;
        if (c == 'a')
            rank = 0;
        else if (c == 'b')
            rank = 0;
        else if (c == '*')
            rank = 1;
        else if (c == '+')
            rank = 2;
        else if (c == '-')
            rank = 2;
    }
    ll f(const ll &a, const ll &b) const
    {
        if (typ == 'a')
            return a;
        if (typ == 'b')
            return b;
        ll x = ls->f(a, b);
        ll y = rs->f(a, b);
        if (typ == '*')
            return x * y;
        if (typ == '+')
            return x + y;
        if (typ == '-')
            return x - y;
        return 0;
    }
    // bool leaf(void)
    // {
    //     return rank <= B;
    // }
};

struct Exp
{
    unique_ptr<SubExp> root;
    ll operator()(const ll &a, const ll &b)
    {
        return root->f(a, b);
    }

    void rotate_left(unique_ptr<SubExp> &t)
    {
        assert(t && t->rs);
        auto r = move(t->rs);
        t->rs = move(r->ls);
        r->ls = move(t);
        t = move(r);
    }

    Exp(char x) : root(make_unique<SubExp>())
    {
        root->set(x);
    }

    void append(unique_ptr<SubExp> &t, unique_ptr<SubExp> &o)
    {
        if (!t->rs)
            t->rs = move(o);
        else
            append(t->rs, o);
        if (t->rs->rank >= t->rank)
            rotate_left(t);
    }

    void push_back(char op, char x)
    {
        auto eop = make_unique<SubExp>();
        auto ex = make_unique<SubExp>();
        ex->set(x);
        eop->set(op);
        eop->rs = move(ex);
        assert(root);
        append(root, eop);
    }
};

const set<char> not_op = {'+', '-', '*', 'a', 'b'};

pair<char, Exp> make_exp(const string &line)
{
    istringstream in(line);
    char a, op, b, eq, first;
    in >> a >> op >> b >> eq >> first;
    assert(a == 'a' && b == 'b' && eq == '=');
    assert(!isdigit(op) && !not_op.contains(op));
    assert(first == 'a' || first == 'b');
    Exp exp(first);
    for (char fop, x; in >> fop >> x;)
    {
        assert(fop == '*' || fop == '+' || fop == '-');
        assert(x == 'a' || x == 'b');
        exp.push_back(fop, x);
    }
    return make_pair(op, move(exp));
}

struct Calculator
{
    map<char, Exp> mp;
    ll eval(const string &line)
    {
        istringstream in(line);
        ll a, b;
        in >> a;
        char op;
        while (in >> op >> b)
        {
            assert(mp.contains(op));
            a = mp.at(op)(a, b);
        }
        return a;
    }
};

void smoke(void)
{
    auto [id, exp] = make_exp("a V b = a + b");
    assert(exp(2, -1) == 1);

    Calculator calc;
    calc.mp.insert(make_exp("a V b = a + b"));
    calc.mp.insert(make_exp("a S b = a - b"));
    calc.mp.insert(make_exp("a M b = a * b"));
    auto check = [&calc](const string &input, const string &expected)
    {
        ostringstream out;
        out << calc.eval(input);
        assert(out.str() == expected);
    };
    check("99999999999999999999 V +1", "4900");
    check("1 S 100000000000000000000", "999995108");
    check("-10000000001 M 10000000001", "999995246");
    check("-0 V +0", "0");
}

template <typename T>
void getnm(istream &is, T &x)
{
    string line;
    getline(is, line);
    stringstream(line) >> x;
}

void solve(void)
{
    int n, m;
    getnm(cin, n);
    Calculator calc;
    for (int i = 0; i < n; ++i)
    {
        string line;
        getline(cin, line);
        calc.mp.insert(make_exp(line));
    }
    getnm(cin, m);
    for (int i = 0; i < m; ++i)
    {
        string line;
        getline(cin, line);
        cout << calc.eval(line) << '\n';
    }
}

int main(void)
{
    smoke();
    solve();
}
