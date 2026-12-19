#include <cstdio>
#include <iostream>
#include <vector>
#include <string>
using namespace std;

int calc(void) {
    int sum = 0;
    for (int i = 1; i <= 100; ++i)
        sum += i;
    return sum;
}
int dbl(int x) {
    return 2 * x;
}
void write(int x) {
    cout << x << endl;
}
int add(int a, int b) {
    return a + b;
}
void super_print(int a1, double a2, char *a3) {
    int sum = dbl(calc());
    write(sum);
    printf("%d%lf%s\n", add(sum, 1), 1.14, "QAQ");
}
int main(void) {
    super_print(114514, 191981.0, "qwq");
}

int f(int x)
{
    if (x % 2 == 0)
        return x / 2;
    else
        return 3 * x + 1;
}


void a2A(const char *s)
{
    int p = 0;
    while (s[p] != 0)
    {
        if ('a' <= s[p] && s[p] <= 'z')
            putchar(s[p] - 'a' + 'A');
        else
            putchar(s[p]);
        ++p;
    }
}


int calc(void)
{
    int sum = 0;
    for (int i = 1; i <= 101; i += 2)
        sum += i;
    return sum;
}


//     结构体名称
struct Book
{
    string name; //成员变量(不一定是基本类型)
    string author; // 作者
    double value; // 价格
}; //  结尾要写分号

Book books[5];

struct Student
{
    string name;
    int chinese;
    int maths;
    int english;

    void produce(void)
    {
        char *str = "Hello world";
        str;
        printf("I'm a student named %s.\n", name.c_str());
    }

    // 返回这个学生的总分
    int total(void)
    {
        return chinese + maths + english;
    }
};

int main(void)
{
    Student s{"LiHua", 100, 100, 100};
    Student t{"LiMing", 120, 140, 144};

    s.produce();
    t.produce();
    printf("His total score is %d.\n", t.total());
}

 












int main(void)
{
    int n = 5;
    vector<int> a(n);
}


