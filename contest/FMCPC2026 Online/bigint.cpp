#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string add(string a, string b)
{
    string c;
    int len = max(a.size(), b.size());
    while (a.size() < len)
    {
        a = '0' + a;
    }
    while (b.size() < len)
    {
        b = '0' + b;
    }

    int jw = 0;
    for (int i = len - 1; i >= 0; --i)
    {
        int ta = a[i] - '0', tb = b[i] - '0';
        int sum = ta + tb + jw;
        jw = sum / 10;
        c = (char)(sum % 10 + '0') + c;
    }
    if (jw > 0)
    {
        c = (char)(jw + '0') + c;
    }
    return c;
}

string mul1(string a, char b)
{
    string c;
    int jw = 0;
    for (int i = a.size() - 1; i >= 0; --i)
    {
        int sum = (a[i] - '0') * (b - '0') + jw;
        jw = sum / 10;
        c = (char)(sum % 10 + '0') + c;
    }
    if (jw > 0)
    {
        c = (char)(jw + '0') + c;
    }
    return c;
}

string mul2(string a, string b)
{
    if (a == "0" || b == "0")
    {
        return "0";
    }

    string ans;
    for (int i = b.size() - 1; i >= 0; --i)
    {
        ans = ans + mul1(a, b[i]);
        a = a + '0';
    }
    return ans;
}

int main(void)
{
    string a, b;
    cin >> a >> b;
    cout << add(a, b);
}


struct BigInt
{
    static string add(string a, string b)
    {
        string c;
        size_t len = max(a.size(), b.size());
        while (a.size() < len)
        {
            a = '0' + a;
        }
        while (b.size() < len)
        {
            b = '0' + b;
        }

        int jw = 0;
        for (int i = len - 1; i >= 0; --i)
        {
            int ta = a[i] - '0', tb = b[i] - '0';
            int sum = ta + tb + jw;
            jw = sum / 10;
            c = (char)(sum % 10 + '0') + c;
        }
        if (jw > 0)
        {
            c = (char)(jw + '0') + c;
        }
        return c;
    }

    static string sub(const string &a, const string &b)
    {
        string c(a.size(), '0');
        size_t j = b.size();
        int jw = 0;
        for (size_t i = a.size(); i > 0;)
        {
            --i;
            int sum = a[i] - '0' - jw;
            if (j) sum -= b[--j] - '0';
            jw = sum < 0;
            c[i] = char('0' + sum + 10 * jw);
        }
        c.erase(0, min(c.find_first_not_of('0'), c.size() - 1));
        return c;
    }

    static string mul(string a, char b)
    {
        string c;
        int jw = 0;
        for (int i = a.size() - 1; i >= 0; --i)
        {
            int sum = (a[i] - '0') * (b - '0') + jw;
            jw = sum / 10;
            c = (char)(sum % 10 + '0') + c;
        }
        if (jw > 0)
        {
            c = (char)(jw + '0') + c;
        }
        return c;
    }

    static string mul(string a, string b)
    {
        if (a == "0" || b == "0")
        {
            return "0";
        }

        string ans = "0";
        for (int i = b.size() - 1; i >= 0; --i)
        {
            if (b[i] != '0')
                ans = add(ans, mul(a, b[i]));
            a = a + '0';
        }
        return ans;
    }

    string x = "0";
    int sign = 1;

    BigInt() = default;
    BigInt(long long x) : BigInt(to_string(x)) {}
    BigInt(string s, int sig = 1)
    {
        if (!s.empty() && (s[0] == '+' || s[0] == '-'))
        {
            if (s[0] == '-')
                sig = -sig;
            s.erase(0, 1);
        }
        auto first = s.find_first_not_of('0');
        if (first == string::npos)
            return;
        s.erase(0, first);
        x = move(s);
        sign = sig;
    }

    bool operator==(const BigInt &) const = default;

    friend BigInt operator+(const BigInt &a, const BigInt &b)
    {
        return addsub(a, b, b.sign);
    }

    friend BigInt operator-(const BigInt &a, const BigInt &b)
    {
        return addsub(a, b, -b.sign);
    }

    friend BigInt operator*(const BigInt &a, const BigInt &b)
    {
        BigInt result;
        result.x = mul(a.x, b.x);
        if (result.x != "0")
            result.sign = a.sign * b.sign;
        return result;
    }

    friend istream &operator>>(istream &in, BigInt &rhs)
    {
        string x;
        if (in >> x)
            rhs = BigInt(move(x));
        return in;
    }

    friend ostream &operator<<(ostream &os, const BigInt &rhs)
    {
        if (rhs.sign < 0)
            os << '-';
        return os << rhs.x;
    }

private:
    static BigInt addsub(const BigInt &a, const BigInt &b, int b_sign)
    {
        if (a.sign == b_sign)
            return BigInt(add(a.x, b.x), a.sign);
        if (a.x == b.x)
            return 0;
        bool swp = a.x.size() == b.x.size() ? a.x < b.x : a.x.size() < b.x.size();
        return BigInt(swp ? sub(b.x, a.x) : sub(a.x, b.x), swp ? b_sign : a.sign);
    }
};
