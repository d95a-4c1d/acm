#include <iostream>
#include <random>
using namespace std;

random_device r_dev;
mt19937 mt(r_dev());

const int MASK = 0xf;

int main(void)
{
    int state = mt() & MASK;
    for (int i = 0; i < 4; ++i)
    {
        cout << (state & 1) << " ";
        state >>= 1;
    }
    cout << "0" << endl;
    cout << (mt() % (int)(1e9 - 1)) + 1;
}


/*


./gen > preference1.in && ./std < preference1.in > preference1.out &&
./gen > preference3.in && ./std < preference3.in > preference3.out &&
./gen > preference4.in && ./std < preference4.in > preference4.out &&
./gen > preference5.in && ./std < preference5.in > preference5.out &&
./gen > preference6.in && ./std < preference6.in > preference6.out &&
./gen > preference7.in && ./std < preference7.in > preference7.out &&
./gen > preference9.in && ./std < preference9.in > preference9.out

*/