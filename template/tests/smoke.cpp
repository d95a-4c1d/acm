#include "../data-structure/dsu.hpp"
#include "../data-structure/fenwick.hpp"
#include "../data-structure/segment-tree.hpp"
#include "../geometry/convex-hull.hpp"
#include "../graph/dijkstra.hpp"
#include "../graph/dinic.hpp"
#include "../graph/vertex-biconnected-components.hpp"
#include "../math/modint.hpp"
#include "../string/prefix-function.hpp"
#include "../string/string-hash.hpp"
#include "../string/prefix-hash.hpp"
#include <unordered_map>
#include <cassert>

int main(void)
{
    DSU dsu(4);
    assert(dsu.merge(0, 1));
    assert(dsu.same(0, 1));

    Fenwick<int> bit(5);
    bit.add(1, 2), bit.add(3, 4);
    assert(bit.sum(1, 3) == 6);
    assert(bit.lower_bound(3) == 3);

    SegmentTree<int> seg(4, 0);
    seg.set(0, 2), seg.set(2, 4);
    assert(seg.query(0, 3) == 6);

    vector<vector<Edge>> g(3);
    g[0].push_back({1, 2});
    g[1].push_back({2, 3});
    assert(dijkstra(g, 0)[2] == 5);

    Dinic<int> flow(4);
    flow.add_edge(0, 1, 2);
    flow.add_edge(0, 2, 1);
    flow.add_edge(1, 3, 2);
    flow.add_edge(2, 3, 1);
    assert(flow.max_flow(0, 3) == 3);

    vector<pair<int, int>> records{{0, 1}, {1, 2}, {2, 0},
                                   {1, 3}, {3, 4}, {4, 1}};
    vertex_bcc::Graph bcc_graph(6, records);
    vertex_bcc::Tarjan tarjan;
    vector<vector<int>> components;
    for (const auto &component : tarjan.find_components(bcc_graph))
    {
        vector<int> ids;
        for (const auto *v : component)
            ids.push_back(v - bcc_graph.verts.data());
        sort(ids.begin(), ids.end());
        components.push_back(move(ids));
    }
    sort(components.begin(), components.end());
    assert((components == vector<vector<int>>{{0, 1, 2}, {1, 3, 4}, {5}}));

    using Mint = ModInt<1000000007>;
    assert(Mint(2).pow(10).val == 1024);
    assert((Mint(6) / Mint(2)).val == 3);

    assert((prefix_function("ababa") == vector<int>{0, 0, 1, 2, 3}));

    unordered_map<string, int, StringHash> strings;
    strings[""] = 1;
    strings["a"] = 2;
    strings[string("a\0b", 3)] = 3;
    strings[string(1, (char)255)] = 4;
    strings["a"] += 5;
    strings.rehash(100);
    assert(strings.size() == 4);
    assert(strings.at("") == 1 && strings.at("a") == 7);
    assert(strings.at(string("a\0b", 3)) == 3);
    assert(strings.at(string(1, (char)255)) == 4);
    string padded = "!abc!";
    assert(StringHash{}(string_view(padded).substr(1, 3)) == StringHash{}("abc"));

    PrefixHash prefix("ababa"), other("aba"), empty;
    assert(prefix.query(0, 3) == prefix.query(2, 5));
    assert(prefix.query(2, 5) == other.query(0, 3));
    assert(prefix.query(0, 2) != prefix.query(1, 3));
    assert(prefix.query(5, 5) == empty.query(0, 0));

    // 对每个子串直接计算多项式，核对区间提取和字节处理。
    string bytes;
    for (int c = 0; c < 256; ++c)
        bytes += (char)c;
    PrefixHash byte_hash(bytes);
    for (size_t l = 0; l <= bytes.size(); ++l)
    {
        PrefixHash::Hash expected{};
        for (size_t r = l; ; ++r)
        {
            assert(byte_hash.query(l, r) == expected);
            if (r == bytes.size())
                break;
            for (int j = 0; j < 2; ++j)
                expected[j] = ((uint64_t)expected[j] * PrefixHash::base[j]
                    + (unsigned char)bytes[r] + 1) % PrefixHash::mod[j];
        }
    }

    vector<Point> points{{0, 0}, {1, 0}, {1, 1}, {0, 1}, {0, 0}};
    assert(convex_hull(points).size() == 4);
    return 0;
}
