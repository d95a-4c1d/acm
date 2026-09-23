#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

struct Segment
{
	int n;
	V<P<char, char>> s;

	char f(char a, char b) { return a == b ? a : 'B'; }
	char flip(char x) { return x ^ 'N' ^ 'H'; }
	
	bool setl(int p, char stop, int o = 1, int l = 0, int r = n)
	{
		if (p < l || p >= r)
			return true;

		if (l == r)
		{
			s[o] = flip(s[o]);
			return s[o] == stop;
		}


		


