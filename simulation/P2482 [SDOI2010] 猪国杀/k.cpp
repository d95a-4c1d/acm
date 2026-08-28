#include <iostream>
#include <stack>
using namespace std;
const int MAXN = 1e6 + 5;

/*
栈：底部封口羽毛球筒
1. 它只能拿最上面的元素
2. 它只能在最上面放元素
3. 先进去的元素后面出来
*/


int main(void)
{
    string s;
    cin >> s;

    stack<char> stk;

    for (int i = 0; i < s.size(); ++i)
    {
        if (s[i] == '(')
            stk.push(s[i]);
        else if (s[i] == ')')
        {
            if (stk.empty())
            {
                cout << "NO\n";
                return 0;
            }
            else
                stk.pop();
        }
    }

    if (stk.empty())
        cout << "YES";
    else
        cout << "NO";
}