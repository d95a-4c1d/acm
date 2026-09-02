#include <iostream>
using namespace std;

const int SIZE = 1000 + 5;
string name[SIZE];
int chinese[SIZE];
int maths[SIZE];
int english[SIZE];

struct Book
{
    string name;
};

int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) // 下标
        cin >> name[i] >> chinese[i] >> maths[i] >> english[i];
    
    int best = 1;
    for (int i = 2; i <= n; ++i) // i: 辅元
        if (chinese[i] + maths[i] + english[i] > chinese[best] + maths[best] + english[best])
            best = i;

    cout << name[best] << ' ' << chinese[best] << ' ' << maths[best] << ' ' << english[best];
}