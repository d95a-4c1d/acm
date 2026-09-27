#pragma once
#include <array>
#include <cassert>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <random>
#include <string_view>
#include <vector>
using namespace std;

// 双模多项式前缀哈希；O(n) 时间和空间预处理，O(1) 查询。
// 下标从 0 开始，query(l, r) 表示左闭右开区间 [l, r)。
// 同一次运行的所有对象共享随机基数，可以跨字符串比较。
// 比较子串时还需比较长度；双模仍可能碰撞，不保证绝对正确。
// 支持空串、内嵌 '\0' 及任意字节；不保留传入的 string_view。
// 用法：PrefixHash h("ababa");
//      bool same = h.query(0, 3) == h.query(2, 5);
struct PrefixHash
{
    using Hash = array<uint32_t, 2>;
    inline static constexpr Hash mod = {1000000007, 1000000009};
    inline static const Hash base = [] {
        mt19937_64 rng((uint64_t)chrono::steady_clock::now().time_since_epoch().count());
        return Hash{
            uniform_int_distribution<uint32_t>(257, mod[0] - 2)(rng),
            uniform_int_distribution<uint32_t>(257, mod[1] - 2)(rng)};
    }();

    vector<Hash> pref, power;

    explicit PrefixHash(string_view s = "") : pref(s.size() + 1), power(s.size() + 1)
    {
        power[0] = {1, 1};
        for (size_t i = 0; i < s.size(); ++i)
        {
            uint32_t c = (unsigned char)s[i] + 1;
            for (int j = 0; j < 2; ++j)
            {
                pref[i + 1][j] = ((uint64_t)pref[i][j] * base[j] + c) % mod[j];
                power[i + 1][j] = (uint64_t)power[i][j] * base[j] % mod[j];
            }
        }
    }

    Hash query(size_t l, size_t r) const
    {
        assert(l <= r && r < pref.size());
        Hash result{};
        for (int j = 0; j < 2; ++j)
            result[j] = (pref[r][j] + (uint64_t)mod[j]
                - (uint64_t)pref[l][j] * power[r - l][j] % mod[j]) % mod[j];
        return result;
    }
};
