#include <iostream>
#include <cstring>

int main(void)
{
    int T;
    std::cin >> T;
    char s[100];
    std::cin.getline(s, 100);
    while(T--)
    {
        std::cin.getline(s, 100);
        if(s[0] == '0')
        {
            puts("0");
            continue;
        }
        int ans = 1;
        if(s[0] == '?') ans = 9;
        for(int i = 1; i < strlen(s); i++)
        {
            if(s[i] == '0')
            {
                ans = 0;
                break;
            }
            if(s[i] == '?') ans *= 10;
        }
        printf("%d\n", ans);
    }
    return 0;
}