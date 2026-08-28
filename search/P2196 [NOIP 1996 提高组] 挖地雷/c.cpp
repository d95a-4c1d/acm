#include <iostream>
#include <algorithm>
using namespace std;

struct Student
{
    string name;
    int chn, mth, eng;

    const bool operator < (const Student &rhs) const
    {
        return chn + mth + eng > rhs.chn + rhs.mth + rhs.eng;
    }
};

Student a[1000 + 5];

int main(void)
{  
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].name >> a[i].chn >> a[i].mth >> a[i].eng;
    stable_sort(a + 1, a + n + 1);
    printf("%s %d %d %d", a[1].name.c_str(), a[1].chn, a[1].mth, a[1].eng);    
}