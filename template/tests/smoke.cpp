#include "../data-structure/dsu.hpp"
#include "../data-structure/fenwick.hpp"
#include "../data-structure/segment-tree.hpp"
#include "../geometry/convex-hull.hpp"
#include "../graph/dijkstra.hpp"
#include "../graph/dinic.hpp"
#include "../graph/vertex-biconnected-components.hpp"
#include "../math/modint.hpp"
#include "../string/prefix-function.hpp"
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

    vector<Point> points{{0, 0}, {1, 0}, {1, 1}, {0, 1}, {0, 0}};
    assert(convex_hull(points).size() == 4);
    return 0;
}
