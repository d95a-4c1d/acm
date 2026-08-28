#include <cstdio>
#include <forward_list>
typedef long long ll;
struct nd;
using ndlst = std::forward_list<nd>;

struct nd
{
    ll begin, end;
    ndlst sons;
    
};