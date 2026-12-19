#include <cstdlib>
#include <cstdio>

int main(void)
{
    while(true)
    {
        system("g++ a.cpp -o a -O2");
        system("g++ std.cpp -o std -O2");
        system("g++ spj.cpp -o spj -O2");
        system("g++ gen.cpp -o gen -O2");
        while(true)
        {
            system("./gen > 4.in");
            system("./a < 4.in > a.out");
            system("./std < 4.in > std.out");
            system("./spj < a.out > a.outj");
            system("./spj < std.out > std.outj");
            if(system("diff a.outj std.outj > diff.out")) return puts("WA"), 0;
            else puts("AC");
        }
    }
}