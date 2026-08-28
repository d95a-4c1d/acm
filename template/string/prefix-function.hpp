#pragma once
#include <string>
#include <vector>
using namespace std;

vector<int> prefix_function(const string &s)
{
    vector<int> pi(s.size());
    for (int i = 1; i < (int)s.size(); ++i)
    {
        int j = pi[i - 1];
        while (j && s[i] != s[j])
            j = pi[j - 1];
        if (s[i] == s[j])
            ++j;
        pi[i] = j;
    }
    return pi;
}
