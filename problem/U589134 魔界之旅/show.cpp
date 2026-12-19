#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <map>
#include <algorithm>
// #define int long long
using namespace std;

struct Student
{
    string name;
    int shuxue;
    int yuwen;
    int yingyu;

    Student(string p_name)
    {
        name = p_name;
        shuxue = yuwen = yingyu = 0;
    }
};

const int MAXN = 1000 + 5;

const double PI = acos(-1);

void example1(void)
{
    int a = 2, b = 3;
    int *p = &a;
    p = &b;
    p = nullptr;
    *p = 2;
}

void example2(void)
{
    int a = 2, b = 3;
    const int &p = a;
    // p = b; : 报错：不能通过 p 修改 a 。
    a = 4; // 可以：可以通过原本的变量名修改 a 。
    cout << a << endl; // 输出一行 4 。
}

void read(int &x)
{
    cin >> x;
}

void read2(int *x)
{
    cin >> *x;
}

int main(void)
{
    int a, b, c;
    char op;
    scanf("%d%c%d=%d", &a, &op, &b, &c);
    printf("%d%c%d %d\n", a, b, c);

    ;
    vector<int> v = {1, 2, 3, 4, 5, 6};
    v.push_back(1);
    // v = {1, 2, 3, 4, 5, 6, 1}

    vector<int> u(10);

    for (int i = 0; i < v.size(); ++i)
    {
        cout << v[i] << endl;
    }

    sort(v.begin(), v.end());
    reverse(v.begin(), v.end());

    map<int, int> mp;

}