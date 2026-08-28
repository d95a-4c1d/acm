#include <cmath>
#include <cfloat>
#include <ctime>
#include <cstdio>
#include <cctype>
#include <assert.h>
#include <random>
#define rep(i, l, r)  for(int i = l; i <= r; ++i)
using namespace std;

mt19937 mt(clock());
uniform_real_distribution<double> accept(0.0, 1.0);

const int MAXN = 1001;
struct vec2
{
    double x, y;
    vec2(void) : x(0.0), y(0.0){}
    vec2(double T)
    {
        double lim = 1e6 * (1-exp(-T));
        uniform_real_distribution<double> off(-lim, lim);
        x = off(mt), y = off(mt);
    }
    vec2(double X, double Y) : x(X), y(Y){}
    double dis(void)const{return sqrt(x * x + y * y);}
    vec2 operator + (const vec2&a)const{return vec2{x + a.x, y + a.y};}
    vec2 operator += (const vec2&a){return *this = *this + a;}
    vec2 operator *= (const double&a){return *this = *this * a;}
    vec2 operator - (const vec2&a)const{return vec2{x - a.x, y - a.y};}
    vec2 operator * (const double&k)const{return vec2{x * k, y * k};}
    //bool operator < (const vec2 &a)const{return dis() < a.dis();}
} a[MAXN];
int n;
double w[MAXN];

vec2 ans;
double ansE = DBL_MAX;

double E(const vec2 &v)
{
    double sum = 0.0;
    rep(i, 1, n) sum += ((a[i] - v).dis() * w[i]);
    sum /= (double) n;
    if(sum < ansE) ansE = sum, ans = v;
    return sum;
}

double P(double dE, double T)
{
    return dE >= 0 ? exp(-dE / T) : 1;
}

const double T0 = 3000.0;
const double Te = 1e-17;
const double C = 0.996;
const time_t tlim = 980000;

int main(void)
{
    time_t begin = clock();
    scanf("%d", &n);
    vec2 sum(0.0, 0.0);
    rep(i, 1, n)
    {
        int x, y, we;
        scanf("%d%d%d", &x, &y, &we);
        a[i] = vec2((double)x, (double)y);
        w[i] = (double)we;
        sum += a[i];
    }
    // printf("%.3f\n", E(vec2(0.577, 1.000)));
    sum *= (1.0 / (double)n);
    vec2 preV = sum;
    double preE = E(preV);
    int cnt = 0;
    while(clock() - begin < tlim)
    {
        ++cnt;
        for(double T = T0; T > Te; T *= C)
        {
            vec2 curV = preV + vec2(T);
            double curE = E(curV);
            if(accept(mt) < P(curE - preE, T)) preE = curE, preV = curV;
        }
    }
    // return printf("%.3lf %.3lf %.3f\n", preV.x, preV.y, preE), 0;
    return printf("%.3lf %.3lf\n", ans.x, ans.y), 0;
}
