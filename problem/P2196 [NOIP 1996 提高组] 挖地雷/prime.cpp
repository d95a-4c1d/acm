#include <iostream>
#include <vector>
using namespace std;

bool is_prime(int x)
{
    for (int i = 2; i < x; ++i)
        if (x % i == 0)
            return false;
    return true;
}

int main(void)
{
    int L; // 口袋剩余容量
    cin >> L;
    vector<int> bag; // 口袋
    for (int i = 2; i <= L; ++i)
        if (is_prime(i))
        {
            L -= i;
            bag.push_back(i); // 放i到口袋里
        }
    for (int i = 0 ; i < bag.size(); ++i)
        cout << bag[i] << endl;

    cout << bag.size();

}