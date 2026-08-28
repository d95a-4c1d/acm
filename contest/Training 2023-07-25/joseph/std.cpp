#include <iostream>
using namespace std;

int dead[30];

int main(void)
{
    int k;
    cin >> k;
    int end_flag = 0; // 表示是否可以结束整个程序
    for (int m = 1;; m++)
    {
        // 好人数量     坏人数量
        int good = k, bad = k;
        int now = 1, count = 0;
        while (bad > 0)
        {
            // 现在是从左往右第now个人数数
            count++;
            // 若没有数满m则不用杀掉，下一个人是第 now + 1 个
            if (count < m)
            {
                now = now + 1;
                if (now > good + bad)
                    now = 1; // 超出去了，回到第一个
            }
            else
            {
                // 判断死的人是好人还是坏人
                if (now <= good) // 前面 good 个人是好人
                {
                    // 好人不能死一个
                    break;
                }
                else
                {
                    bad--;
                }
                
                // 坏人全杀完了，当前的 m 就是最小的符合条件的 m 。
                if (bad == 0)
                {
                    end_flag = 1;
                    break;
                }
                
                if (now <= good + bad)
                {
                    // 这个人死后下一个人补回这个人的位置，所以下一个人还是第 now 个
                    now = now;
                }
                else
                {
                    // 死的人是最后一个，回到第一个人
                    now = 1;
                }

                // 重新开始数
                count = 0;
            }
        }

        // 判断找到没有
        if (end_flag)
        {
            cout << m;
            break;
        }
    }
}