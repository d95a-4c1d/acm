#include <cstdio>
#include <cmath>
#include <ctime>
#include <random>
#include <vector>
#include <numeric>
#include <utility>
#include <tuple>
#include <algorithm>
using namespace std;
typedef uniform_int_distribution<> rd;

const double T0 = 1e5, Te = 1e-9;
const double k = 0.99997;
random_device dev;
mt19937 gen(dev());
uniform_real_distribution<> rr(0.0, 1.0);

double e(const vector<pair<int, int>> &v, int lim)
{
    vector<int> bac(lim);
    for(auto i : v) bac[i.second] += i.first;
    double avg = accumulate(bac.begin(), bac.end(), 0.0) / lim;
    double s = 0.0;
    for(auto i : bac) s += ((double)i - avg) * ((double)i - avg);
    return s;
}

double p(double dE, double T)
{
    if(dE < 0) return 1;
    return exp(-dE / T);
}

vector<vector<int>> genv(vector<int> &a, int m)
{
    shuffle(a.begin(), a.end(), gen);
    vector<vector<int>> res(m);
    int l = 0, r = a.size() - 1, left = m - 1;
    for(auto &i : res)
    {
        int p = rd(l, r - left)(gen);
        res.push_back(vector<int>(a.begin(), next(a.begin(), p)));
    }
}

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    uniform_int_distribution<> rdm(0, m - 1);
    uniform_int_distribution<> rdn(0, n - 1);
    vector<pair<int, int>> a(n);
    for(auto &i : a)
        scanf("%d", &i.first),
        i.second = rdm(gen);
    
    double preE = e(a, m), ans = preE;
    for(double T = T0; T > Te; T *= k)
    {
        int pos = rdn(gen);
        a[pos].second = rdm(gen);
        double E = e(a, m);
        ans = min(ans, E);
        if(rr(gen) < p(E - preE, T)) preE = E;
    }
    printf("%.2f\n", preE);
}