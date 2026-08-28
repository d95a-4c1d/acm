#include <iostream>
#include <random>
using namespace std;

random_device r_dev;
mt19937 mt(r_dev());

int main(void)
{
    cout << (mt() % 1000000) + 1;
}

/*

./gen > diagnosis0.in && ./std < diagnosis0.in > diagnosis0.out &&
./gen > diagnosis1.in && ./std < diagnosis1.in > diagnosis1.out &&
./gen > diagnosis2.in && ./std < diagnosis2.in > diagnosis2.out &&
./gen > diagnosis3.in && ./std < diagnosis3.in > diagnosis3.out &&
./gen > diagnosis4.in && ./std < diagnosis4.in > diagnosis4.out &&
./gen > diagnosis5.in && ./std < diagnosis5.in > diagnosis5.out &&
./gen > diagnosis6.in && ./std < diagnosis6.in > diagnosis6.out &&
./gen > diagnosis7.in && ./std < diagnosis7.in > diagnosis7.out &&
./gen > diagnosis8.in && ./std < diagnosis8.in > diagnosis8.out &&
./gen > diagnosis9.in && ./std < diagnosis9.in > diagnosis9.out







*/