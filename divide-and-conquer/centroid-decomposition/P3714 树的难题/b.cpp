#include <iostream>

using namespace std;

int main(void)
{
    int sum = 0;

    for (int i = 1; i <= 50; i = i + 1)
    {
        int score;
        cin >> score;
        sum = sum + score;
    }

    cout << sum << endl;
}
/*

我有 50 个学生，
每个学生都有一个成绩

我想计算他们成绩的平均数

请你编程帮我解决这个问题。

具体地， 输入 50 个数， 每个数
之间用空格隔开
输出这 50 个数的平均值（平均值要
求输出一个小数）

*/