#include <iostream>
#include <string>
// A-Z 65-90
// a-z 97-122
// 0-9 48-57
int main(void)
{
    std::string s;
    std::cin>>s;
    int cntnum = 0, cnta = 0, cntA = 0;
    for(auto i : s)
    {
        if(48 <= i && i <= 57) cntnum++;
        else if(97 <= i && i <= 122) cnta++;
        else if(65 <= i && i <= 90) cntA++;
    }
    return printf("%d %d %d\n", cntnum, cnta, cntA), 0;
}