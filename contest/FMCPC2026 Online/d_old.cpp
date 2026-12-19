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

struct BigInt
{
private:
    string digits;
    bool negative;

    BigInt(string magnitude, bool sign) : digits(move(magnitude)), negative(sign)
    {
        size_t first = digits.find_first_not_of('0');
        if (first == string::npos)
        {
            digits = "0";
            negative = false;
        }
        else
            digits.erase(0, first);
    }

    static BigInt add(const BigInt &a, const BigInt &b, bool sign_a, bool sign_b)
    {
        bool same_sign = sign_a == sign_b;
        if (!same_sign && (a.digits.size() < b.digits.size() ||
            (a.digits.size() == b.digits.size() && a.digits < b.digits)))
            return add(b, a, sign_b, sign_a);

        string result;
        result.reserve(max(a.digits.size(), b.digits.size()) + 1);
        size_t i = a.digits.size(), j = b.digits.size();
        int carry = 0;
        while (i || j || carry)
        {
            int left = i ? a.digits[--i] - '0' : 0;
            int right = j ? b.digits[--j] - '0' : 0;
            int digit = left + (same_sign ? right : -right) + carry;
            carry = (digit >= 10) - (digit < 0);
            result.push_back(static_cast<char>('0' + digit - 10 * carry));
        }
        reverse(result.begin(), result.end());
        return BigInt(move(result), sign_a);
    }

public:
    BigInt(long long value = 0) : digits(to_string(value)), negative(value < 0)
    {
        if (negative)
            digits.erase(0, 1);
    }

    bool operator==(const BigInt &) const = default;

    friend BigInt operator+(const BigInt &a, const BigInt &b)
    {
        return add(a, b, a.negative, b.negative);
    }

    friend BigInt operator-(const BigInt &a, const BigInt &b)
    {
        return add(a, b, a.negative, !b.negative);
    }

    friend BigInt operator*(const BigInt &a, const BigInt &b)
    {
        if (a.digits == "0" || b.digits == "0")
            return 0;

        string result(a.digits.size() + b.digits.size(), '0');
        for (size_t i = a.digits.size(); i-- > 0;)
        {
            int carry = 0, left = a.digits[i] - '0';
            for (size_t j = b.digits.size(); j-- > 0;)
            {
                char &digit = result[i + j + 1];
                int product = left * (b.digits[j] - '0') + (digit - '0') + carry;
                digit = static_cast<char>('0' + product % 10);
                carry = product / 10;
            }
            result[i] = static_cast<char>('0' + carry);
        }
        return BigInt(move(result), a.negative != b.negative);
    }

    friend istream &operator>>(istream &in, BigInt &value)
    {
        istream::sentry sentry(in);
        if (!sentry)
            return in;

        auto *buffer = in.rdbuf();
        int c = buffer->sgetc();
        bool negative = c == '-';
        if (c == '+' || c == '-')
            c = buffer->snextc();

        string digits;
        for (; c >= '0' && c <= '9'; c = buffer->snextc())
            digits.push_back(static_cast<char>(c));
        if (digits.empty())
            in.setstate(ios::failbit);
        else
            value = BigInt(move(digits), negative);
        if (c == char_traits<char>::eof())
            in.setstate(ios::eofbit);
        return in;
    }

    friend ostream &operator<<(ostream &out, const BigInt &value)
    {
        return out << (value.negative ? "-" + value.digits : value.digits);
    }
};

using ll = BigInt;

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
    check("99999999999999999999V+1", "100000000000000000000");
    check("1S100000000000000000000", "-99999999999999999999");
    check("-10000000001M10000000001", "-100000000020000000001");
    check("-000V+000", "0");
}

template <typename T>
void getnm(istream &is, T &x)
{
    string line;
    getline(is, line);
    stringstream in(line);
    in >> x;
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
