#pragma once
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string_view>
using namespace std;

// 字符串键哈希：O(|s|) 时间、O(1) 额外空间，支持空串及内嵌 '\0'。
// 用法：unordered_map<string, int, StringHash> mp;
//      unordered_set<string, StringHash> st;
// 容器仍保存并比较原串，哈希冲突不会影响正确性。
// 随机种子在本次运行中固定；哈希值不能用于持久化或密码学用途。
// 这是整串哈希，不提供 O(1) 子串哈希查询。
struct StringHash
{
    using u64 = uint64_t;

    static u64 mix(u64 x) noexcept
    {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    inline static const u64 seed = mix(
        (u64)chrono::steady_clock::now().time_since_epoch().count());

    size_t operator()(string_view s) const noexcept
    {
        u64 h = seed;
        for (unsigned char c : s)
            h = mix(h ^ (u64)c);
        return (size_t)mix(h ^ (u64)s.size());
    }
};
