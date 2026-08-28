#include <iostream>
#include <bitset>
using namespace std;
int main(void)
{
    unsigned long long n, k;
    std::cin >> n >> k;
    std::cout << bitset<64>(k ^ (k >> 1)).to_string().substr(64-n, n) << endl;
    return 0;
}