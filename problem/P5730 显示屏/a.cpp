#include <cstdio>
#include <iostream>
#include <string>
using namespace std;

char t[5][40] = {
"XXX\0..X\0XXX\0XXX\0X.X\0XXX\0XXX\0XXX\0XXX\0XXX",
"X.X\0..X\0..X\0..X\0X.X\0X..\0X..\0..X\0X.X\0X.X",
"X.X\0..X\0XXX\0XXX\0XXX\0XXX\0XXX\0..X\0XXX\0XXX",
"X.X\0..X\0X..\0..X\0..X\0..X\0X.X\0..X\0X.X\0..X",
"XXX\0..X\0XXX\0XXX\0..X\0XXX\0XXX\0..X\0XXX\0XXX"};

int main(void)
{
    int n;
    string s;
    cin >> n >> s;

    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < n; ++j)
            cout << t[i] + 4 * (s[j] - '0') << (j == n - 1 ? '\n' : '.');
}