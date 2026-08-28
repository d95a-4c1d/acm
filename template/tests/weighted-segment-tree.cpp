#include "../data-structure/weighted-segment-tree.hpp"
#include <cassert>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <iostream>
#include <iterator>
#include <set>
using namespace std;
using ll = long long;

// 暴力数据结构：用 multiset 模拟
struct brute {
    multiset<int, greater<int>> s; // 从大到小排序
    
    void ins(int x, int val = 1) {
        if (val == 1) s.insert(x);
        else s.erase(s.find(x));
    }
    
    int kth(int k) {
        auto it = s.begin();
        advance(it, k - 1);
        return *it;
    }
    
    ll sum_topk(int k) {
        ll res = 0;
        auto it = s.begin();
        for (int i = 0; i < k && it != s.end(); i++, ++it)
            res += *it;
        return res;
    }
};

int main() {
    const int N = 2000;
    const int V = 1000;    // 值域大小
    const int R = 1024;    // w_sgt 的 n（大于 V 的 2 的幂）

    srand(time(0));

    for (int round = 0; round < 500; round++) {
        w_sgt s(R);
        brute b;
        int tot = 0;

        for (int op = 0; op < N; op++) {
            int type = rand() % 10;

            if (tot == 0 || type < 7) {
                // 插入
                int x = rand() % V;
                s.ins(x);
                b.ins(x);
                tot++;
            } else if (type < 9) {
                // 删除（随机删一个存在的数）
                if (tot > 0) {
                    // 从暴力里随机取一个存在的值
                    int idx = rand() % tot;
                    auto it = b.s.begin();
                    advance(it, idx);
                    int x = *it;
                    s.ins(x, -1);
                    b.ins(x, -1);
                    tot--;
                }
            } else {
                // 查询
                if (tot > 0) {
                    int k = rand() % tot + 1;

                    int got_k = s.kth(k);
                    int exp_k = b.kth(k);
                    if (got_k != exp_k) {
                        cerr << "Round " << round << " op " << op << ": kth(" << k << ") "
                             << "got " << got_k << " expected " << exp_k << endl;
                        return 1;
                    }

                    ll got_s = s.sum_topk(k);
                    ll exp_s = b.sum_topk(k);
                    if (got_s != exp_s) {
                        cerr << "Round " << round << " op " << op << ": sum_topk(" << k << ") "
                             << "got " << got_s << " expected " << exp_s << endl;
                        return 1;
                    }
                }

                // 边界测试
                if (s.sum_topk(0) != 0) {
                    cerr << "sum_topk(0) != 0" << endl;
                    return 1;
                }
                ll full = s.sum_topk(tot + 100);
                ll full2 = s.sum_topk(tot);
                if (full != full2) {
                    cerr << "sum_topk with k > total mismatch" << endl;
                    return 1;
                }
            }
        }
    }
    cerr << "All duipai passed! (500 rounds, " << N << " ops each)" << endl;
    return 0;
}
