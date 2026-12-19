#include <cstdio>
#include <algorithm>

using namespace std;
typedef long long ll;

const int _1_1_1 = 1721424;
const int _1_1_1600 = 2305448;
const int CYCLE1 = 3 * 365 + 366;
const int CYCLE2 = 100 * CYCLE1 - 3;
const int CYCLE3 = 25 * CYCLE1 - 1;
// const int DLIMIT[] =     {0, 31, 28, 31,  30,  31,  30,  31,  31,  30,  31,  30,  31};
const int SDLIMIT[] =       {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};
const int SDLIMIT_RUN[] =   {0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366};

int solve4(int r)
{
    
}


int solve400(int r)
{
    ;
}

int main(void)
{
    int Q;
    scanf("%d", &Q);
    while(Q--)
    {
        ll r;
        scanf("%lld", &r);
        if(r < _1_1_1)
        {
            ll m = 0, y = -4713;
            y += (r / CYCLE1) * 4, r = r % CYCLE1;
            if(r >= 366)
            {
                r -= 366, ++y;
                y += (r / 365), r = r % 365;
                m = lower_bound(SDLIMIT+1, SDLIMIT+13, r+1) - SDLIMIT;
                r -= SDLIMIT[m-1];
                printf("%lld %lld %lld BC\n", r+1, m, -y);
            }
            else
            {
                m = lower_bound(SDLIMIT_RUN+1, SDLIMIT_RUN+13, r+1) - SDLIMIT_RUN;
                r -= SDLIMIT_RUN[m-1];
                printf("%lld %lld %lld BC\n", r+1, m, -y);
            }
        }
        else if(r < _1_1_1600)
        {
            ll m = 0, y = 1;
            r -= _1_1_1;
            y += (r / CYCLE1) * 4, r = r % CYCLE1;
            if(r < 365 * 3)
            {
                y += (r / 365), r = r % 365;
                m = lower_bound(SDLIMIT+1, SDLIMIT+13, r+1) - SDLIMIT;
                r -= SDLIMIT[m-1];
                printf("%lld %lld %lld\n", r+1, m, y);
            }
            else
            {
                r -= 365 * 3;
                m = lower_bound(SDLIMIT_RUN+1, SDLIMIT_RUN+13, r+1) - SDLIMIT_RUN;
                r -= SDLIMIT_RUN[m-1];
                printf("%lld %lld %lld\n", r+1, m, y);
            }
        }
        else
        {
            ll m = 0, y = 1600;
            r -= _1_1_1600;
            y += (r / CYCLE2) * 400, r = r % CYCLE2;
            if(r < CYCLE3 * 3)
            {
                y += (r / CYCLE3) * 100, r = r % CYCLE3;
                if(r < CYCLE1 * 24)
                {
                    y += (r / CYCLE1) * 4, r = r % CYCLE1;
                    if(r < 365 * 3)
                    {
                        y += (r / 365), r = r % 365;
                        m = lower_bound(SDLIMIT+1, SDLIMIT+13, r+1) - SDLIMIT;
                        r -= SDLIMIT[m-1];
                        printf("%lld %lld %lld\n", r+1, m, y);
                    }
                    else
                    {
                        r -= 365 * 3;
                        m = lower_bound(SDLIMIT_RUN+1, SDLIMIT_RUN+13, r+1) - SDLIMIT_RUN;
                        r -= SDLIMIT_RUN[m-1];
                        printf("%lld %lld %lld\n", r+1, m, y);
                    }
                }
                else
                {
                    y += (r / 365), r = r % 365;
                    m = lower_bound(SDLIMIT+1, SDLIMIT+13, r+1) - SDLIMIT;
                    r -= SDLIMIT[m-1];
                    printf("%lld %lld %lld\n", r+1, m, y);
                }
            }
            else
            {
                y += (r / CYCLE1) * 4, r = r % CYCLE1;
                if(r < 365 * 3)
                {
                    y += (r / 365), r = r % 365;
                    m = lower_bound(SDLIMIT+1, SDLIMIT+13, r+1) - SDLIMIT;
                    r -= SDLIMIT[m-1];
                    printf("%lld %lld %lld\n", r+1, m, y);
                }
                else
                {
                    r -= 365 * 3;
                    m = lower_bound(SDLIMIT_RUN+1, SDLIMIT_RUN+13, r+1) - SDLIMIT_RUN;
                    r -= SDLIMIT_RUN[m-1];
                    printf("%lld %lld %lld\n", r+1, m, y);
                }
            }
        }
    }
}