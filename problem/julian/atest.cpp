#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <sstream>
#define IOFAST ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr)
using namespace std;
const int DLIMIT[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const int MAXN = (int)1e7 + 5;
struct Date
{
    int d, m, y;
    bool run;
    bool operator == (const Date x) const {return d == x.d && m == x.m && y == x.y;}
    Date operator ++ (void)
    {
        if(*this == Date{4, 10, 1582}) return *this = Date{15, 10, 1582};
        int dlimit = DLIMIT[m];
        if(run && m == 2) dlimit = 29;
        if(d + 1 <= dlimit) return *this = Date{d+1, m, y, run};
        if(m + 1 <= 12) return *this = Date{1, m+1, y, run};
        if(y < -1) return *this = Date{1, 1, y+1, (-(y+1)-1) % 4 == 0};
        if(y == -1) return *this = Date{1, 1, 1, false};
        if(y < 1582) return *this = Date{1, 1, y+1, (y+1) % 4 == 0};
        return *this = Date{1, 1, y+1, (y+1) % 400 == 0 || ((y+1) % 4 == 0 && (y+1) % 100 != 0)};
    }
    string to_string(void)
    {
        stringstream ss;
        ss << d << ' ' << m << ' ' << abs(y);
        if(y < 0) ss << " BC";
        return ss.str();
    }
} table[MAXN];

void gentable(void)
{
    Date date = table[0] = Date{1, 1, -4713, true};
    for(int i = 1; i < MAXN; ++i)
    {
        table[i] = ++date;
        if(date == Date{1, 1, 4}) cout << date.to_string() << " : " << i << '\n';
        if(date == Date{1, 1, 1600}) cout << date.to_string() << " : " << i << '\n';
    }
}

int main(void)
{
    //IOFAST;
    gentable();
    int Q, r;
    cin >> Q;
    while(Q--) cin >> r, cout << table[r].to_string() << endl;
    return 0;
}