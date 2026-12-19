#include <iostream>
#include <sstream>
#include <random>
std::mt19937 rd(114514);

const int MAXN = 1e5 + 5;
int a[MAXN], t[MAXN], n;
std::stringstream ss;

void swap(int i, int j)
{
}

void quicksort(int l, int r)
{
    if(l == r) return;
    int m = (l + r) / 2;
    int p = rd() % (r - l + 1) + l;    
}
