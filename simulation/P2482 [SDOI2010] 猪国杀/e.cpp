#include <cstdio>
#include <string>
#include <map>
#include <algorithm>
using namespace std;

int main(void)
{
    map<char, char> match = {
        {'{', '}'},
        {'(', ')'},
        {'[', ']'}
    };

    string stk;
    int ch, cnt = 0, ans = 0;

    while ((ch = getchar()) != EOF)
        if (match[stk.back()] == ch)
            ++cnt,
            stk.pop_back();
        else if (match.contains(ch))
            stk.push_back(ch);
        else
            ans = max(ans, cnt),
            cnt = 0,
            stk.clear();

    printf("%d", 2 * ans);
}