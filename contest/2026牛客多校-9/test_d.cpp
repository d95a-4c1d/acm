// test_d.cpp — d.cpp 中 DSU（树上启发式合并）的单元测试
//
// 约定（与 d.cpp 中 dfs_dsu 的实现一致）：
//   bac[u] 中的元素 (y, id) 表示一条后向边：下端点 u，目标深度 = dep[u] + y。
//   （main 里读入的 (x, s) 即 bac[x].push_back({s, i})，s 通常 <= 0。）
//
// 被测试的语义（自底向上）：
//   对每个节点 u（后序），统计 subtree(u) 内"仍存活"的后向边目标深度；
//   若某个深度出现 >= 2 次，则这些边全部标记 dead 并从集合中删除，
//   不再参与祖先节点的统计（关键：被删的边不影响上层判定）。
//   dfs_dsu 返回的 multimap 每个 key 至多出现一次，内容为存活边的 (目标深度, id)。
//
// 编译运行：
//   g++ -std=c++20 -Wall -Wextra -O2 test_d.cpp -o test_d && ./test_d

#define main d_main // 避免与 d.cpp 里的 main 冲突
#include "d.cpp"
#undef main

#include <functional>
#include <iostream>
#include <map>
#include <random>

static int g_checks = 0, g_failed = 0;

#define CHECK(cond)                                                        \
    do                                                                     \
    {                                                                      \
        ++g_checks;                                                        \
        if (!(cond))                                                       \
        {                                                                  \
            std::cout << "FAIL " << __FILE__ << ':' << __LINE__ << "  "    \
                      << #cond << '\n';                                    \
            ++g_failed;                                                    \
        }                                                                  \
    } while (0)

static mmii make_mm(std::initializer_list<std::pair<int, int>> il)
{
    return mmii(il.begin(), il.end());
}

// ---------- kill ----------

static void test_kill()
{
    DSU d(4, 3, Vec<Vec<int>>(5), {});
    mmii a = make_mm({{1, 0}, {1, 1}, {2, 2}, {3, 3}});

    d.kill(a, 1);
    CHECK(a.size() == 2);
    CHECK(a.count(1) == 0);
    CHECK(a.count(2) == 1 && a.find(2)->second == 2);
    CHECK(a.count(3) == 1 && a.find(3)->second == 3);
    CHECK(d.dead[0] && d.dead[1]);
    CHECK(!d.dead[2] && !d.dead[3]);

    d.kill(a, 99); // 不存在的 key：无副作用
    CHECK(a.size() == 2);
}

// ---------- wash ----------

static void test_wash()
{
    // 两边都出现的 key：全部删除并标记 dead
    DSU d(4, 3, Vec<Vec<int>>(5), {});
    mmii a = make_mm({{1, 0}, {2, 1}});
    mmii b = make_mm({{1, 2}, {3, 3}});
    d.wash(a, b);
    CHECK(a.size() == 1 && a.count(2) == 1 && a.find(2)->second == 1);
    CHECK(b.size() == 1 && b.count(3) == 1 && b.find(3)->second == 3);
    CHECK(d.dead[0] && d.dead[2]);
    CHECK(!d.dead[1] && !d.dead[3]);

    // a 内部重复（count == 2），b 为空：同样被删
    DSU d2(4, 3, Vec<Vec<int>>(5), {});
    mmii a2 = make_mm({{1, 0}, {1, 1}, {4, 2}});
    mmii b2;
    d2.wash(a2, b2);
    CHECK(a2.size() == 1 && a2.count(4) == 1);
    CHECK(d2.dead[0] && d2.dead[1] && !d2.dead[2]);

    // a 中出现 2 次、b 中出现 1 次：三边全 dead
    DSU d3(4, 3, Vec<Vec<int>>(5), {});
    mmii a3 = make_mm({{1, 0}, {1, 1}});
    mmii b3 = make_mm({{1, 2}});
    d3.wash(a3, b3);
    CHECK(a3.empty() && b3.empty());
    CHECK(d3.dead[0] && d3.dead[1] && d3.dead[2]);

    // 只在单边出现、且数量为 1 的 key：保留
    DSU d4(4, 3, Vec<Vec<int>>(5), {});
    mmii a4 = make_mm({{2, 0}});
    mmii b4 = make_mm({{1, 1}});
    d4.wash(a4, b4);
    CHECK(a4.size() == 1 && b4.size() == 1);
    CHECK(!d4.dead[0] && !d4.dead[1]);
}

// ---------- init ----------

static void test_init()
{
    // 树形：1-2-4、1-2-5-7、1-3-6
    int n = 7;
    Vec<Vec<int>> e(n + 1);
    e[1] = {2, 3};
    e[2] = {1, 4, 5};
    e[3] = {1, 6};
    e[4] = {2};
    e[5] = {2, 7};
    e[6] = {3};
    e[7] = {5};

    DSU d(n, 0, e, {});
    CHECK(d.init(1, 0, 0) == 7); // 返回子树大小

    // 子树大小：4:1, 7:1, 5:2, 6:1, 3:2, 2:4, 1:7
    CHECK(d.init(4, 2, 2) == 1);
    CHECK(d.init(5, 2, 2) == 2);
    CHECK(d.init(2, 1, 1) == 4);
    CHECK(d.init(3, 1, 1) == 2);

    Vec<int> exp_dep = {0, 0, 1, 1, 2, 2, 2, 3};
    for (int u = 1; u <= n; ++u)
        CHECK(d.dep[u] == exp_dep[u]);

    // 重儿子：1->2(4>2), 2->5(2>1), 3->6, 5->7；叶子为 0
    Vec<int> exp_heavy = {0, 2, 5, 6, 0, 7, 0, 0};
    for (int u = 1; u <= n; ++u)
        CHECK(d.heavy[u] == exp_heavy[u]);

    // 子树大小平局时取第一个儿子
    int n2 = 3;
    Vec<Vec<int>> e2(n2 + 1);
    e2[1] = {2, 3};
    e2[2] = {1};
    e2[3] = {1};
    DSU d2(n2, 0, e2, {});
    d2.init(1, 0, 0);
    CHECK(d2.heavy[1] == 2);
}

// ---------- dfs_dsu：手工用例 ----------

// 链 1-2-3：
//   a) 边 2->(深度0) 和 3->(深度0)：目标深度相同 -> 两条都 dead
//   b) 边 2->(深度0) 和 3->(深度1)：目标深度不同 -> 都存活
static void test_dfs_chain()
{
    int n = 3;
    Vec<Vec<int>> e(n + 1);
    e[1] = {2};
    e[2] = {1, 3};
    e[3] = {2};

    Vec<Vec<pii>> bac(n + 1);
    bac[2] = {{-1, 1}}; // 目标深度 = dep[2] + (-1) = 0（节点 1）
    bac[3] = {{-2, 2}}; // 目标深度 = dep[3] + (-2) = 0（节点 1）
    DSU d(n, 2, e, bac);
    d.init(1, 0, 0);
    mmii res = d.dfs_dsu(1, 0);
    CHECK(res.empty());
    CHECK(d.dead[1] && d.dead[2]);

    Vec<Vec<pii>> bac2(n + 1);
    bac2[2] = {{-1, 1}}; // 深度 0（节点 1）
    bac2[3] = {{-1, 2}}; // 深度 1（节点 2）
    DSU d2(n, 2, e, bac2);
    d2.init(1, 0, 0);
    res = d2.dfs_dsu(1, 0);
    CHECK(res.size() == 2);
    CHECK(res.count(0) == 1 && res.find(0)->second == 1);
    CHECK(res.count(1) == 1 && res.find(1)->second == 2);
    CHECK(!d2.dead[1] && !d2.dead[2]);
}

// 星形带两分支（1 的子树为 2-4 和 3-5）：
//   a) 4->(深度1) 与 5->(深度1)：目标深度相同但目标节点不同（节点2 和 节点3），
//      在 subtree(1) 内仍算冲突 -> 两条都 dead（反直觉点）
//   b) 4->(深度0) 与 5->(深度1)：不同深度 -> 都存活
static void test_dfs_branches()
{
    int n = 5;
    Vec<Vec<int>> e(n + 1);
    e[1] = {2, 3};
    e[2] = {1, 4};
    e[3] = {1, 5};
    e[4] = {2};
    e[5] = {3};

    Vec<Vec<pii>> bac(n + 1);
    bac[4] = {{-1, 1}}; // 目标深度 = 2 + (-1) = 1（节点 2）
    bac[5] = {{-1, 2}}; // 目标深度 = 2 + (-1) = 1（节点 3）
    DSU d(n, 2, e, bac);
    d.init(1, 0, 0);
    mmii res = d.dfs_dsu(1, 0);
    CHECK(res.empty());
    CHECK(d.dead[1] && d.dead[2]);

    Vec<Vec<pii>> bac2(n + 1);
    bac2[4] = {{-2, 1}}; // 深度 0（节点 1）
    bac2[5] = {{-1, 2}}; // 深度 1
    DSU d2(n, 2, e, bac2);
    d2.init(1, 0, 0);
    res = d2.dfs_dsu(1, 0);
    CHECK(res.size() == 2);
    CHECK(res.find(0)->second == 1 && res.find(1)->second == 2);
    CHECK(!d2.dead[1] && !d2.dead[2]);
}

// 同一个节点 bac 内部就有两条目标深度相同的边：叶子处即被 wash 删除
static void test_dfs_self_dup()
{
    Vec<Vec<pii>> bac(2);
    bac[1] = {{0, 0}, {0, 1}}; // dep[1] = 0，目标深度均为 0
    DSU d(1, 1, Vec<Vec<int>>(2), bac);
    d.init(1, 0, 0);
    mmii res = d.dfs_dsu(1, 0);
    CHECK(res.empty());
    CHECK(d.dead[0] && d.dead[1]);
}

// 两条冲突边恰好都落在轻儿子里（重儿子无结果）：
// 它们先被并进 self，再由 wash 按 count>1 删除
static void test_dfs_light_dup()
{
    // 1 的子节点为 2, 3, 4，heavy[1] = 2（第一个儿子）
    int n = 4;
    Vec<Vec<int>> e(n + 1);
    e[1] = {2, 3, 4};
    e[2] = {1};
    e[3] = {1};
    e[4] = {1};

    Vec<Vec<pii>> bac(n + 1);
    bac[3] = {{-1, 1}}; // dep[3] = 1，目标深度 0
    bac[4] = {{-1, 2}}; // dep[4] = 1，目标深度 0
    DSU d(n, 2, e, bac);
    d.init(1, 0, 0);
    CHECK(d.heavy[1] == 2);
    mmii res = d.dfs_dsu(1, 0);
    CHECK(res.empty());
    CHECK(d.dead[1] && d.dead[2]);
}

// run() 封装：init + dfs_dsu，返回 dead 数组
static void test_run()
{
    int n = 3;
    Vec<Vec<int>> e(n + 1);
    e[1] = {2};
    e[2] = {1, 3};
    e[3] = {2};
    Vec<Vec<pii>> bac(n + 1);
    bac[3] = {{-2, 1}}; // 目标深度 0（节点 1），唯一一条边 -> 存活
    DSU d(n, 1, e, bac);
    Vec<bool> res = d.run();
    CHECK(!res[1]);
}

// ---------- 三个样例回归 ----------

static void test_samples()
{
    // d1: 树 1-2-4、1-2-5、1-3；边 (4,0),(5,0),(3,0),(2,3) -> 0011
    {
        int n = 5, m = 4;
        Vec<Vec<int>> e(n + 1);
        e[1] = {2, 3};
        e[2] = {1, 4, 5};
        e[3] = {1};
        e[4] = {2};
        e[5] = {2};
        Vec<Vec<pii>> bac(n + 1);
        bac[4] = {{0, 1}}; // 目标深度 2
        bac[5] = {{0, 2}}; // 目标深度 2
        bac[3] = {{0, 3}}; // 目标深度 1
        bac[2] = {{3, 4}}; // 目标深度 4
        DSU d(n, m, e, bac);
        Vec<bool> res = d.run(); // res[i] = 边 i 是否 dead；main 输出 !res[i]
        CHECK(res[1] && res[2] && !res[3] && !res[4]);
    }
    // d2: 树 1-2-3、1-2-4；边 (3,0),(4,0),(2,1),(1,2),(4,5) -> 00011
    {
        int n = 4, m = 5;
        Vec<Vec<int>> e(n + 1);
        e[1] = {2};
        e[2] = {1, 3, 4};
        e[3] = {2};
        e[4] = {2};
        Vec<Vec<pii>> bac(n + 1);
        bac[3] = {{0, 1}};          // 目标深度 2
        bac[4] = {{0, 2}, {5, 5}};  // 目标深度 2 和 7
        bac[2] = {{1, 3}};          // 目标深度 2
        bac[1] = {{2, 4}};          // 目标深度 2
        DSU d(n, m, e, bac);
        Vec<bool> res = d.run(); // res[i] = 边 i 是否 dead；main 输出 !res[i]
        // 边 1/2/3 的目标深度均为 2 且在 subtree(2) 内 -> 节点 2 处互相杀死；
        // 边 4 下端点在根 1，同类深度对手已死 -> 存活；边 5 深度 7 唯一 -> 存活
        CHECK(res[1] && res[2] && res[3] && !res[4] && !res[5]);
    }
    // d3: 树 1-2；边 (2,0),(1,1) -> 00（两条目标深度均为 1）
    {
        int n = 2, m = 2;
        Vec<Vec<int>> e(n + 1);
        e[1] = {2};
        e[2] = {1};
        Vec<Vec<pii>> bac(n + 1);
        bac[2] = {{0, 1}}; // 目标深度 1
        bac[1] = {{1, 2}}; // 目标深度 1
        DSU d(n, m, e, bac);
        Vec<bool> res = d.run(); // res[i] = 边 i 是否 dead；main 输出 !res[i]
        CHECK(res[1] && res[2]);
    }
}

// ---------- 随机对拍 ----------

// 自底向上暴力模拟（O(n^2)）：
//   每个节点把自身 bac（加上目标深度偏移）和儿子们"仍存活"的边合并，
//   同一深度出现 >= 2 次则整组标记 dead 并从集合中移除（不再参与祖先统计）。
static Vec<bool> brute_dead(int n, const Vec<Vec<int>> &e, const Vec<Vec<pii>> &bac)
{
    Vec<int> dep(n + 1, 0);
    std::function<void(int, int)> dfs = [&](int u, int p) {
        for (int v : e[u])
            if (v != p)
                dep[v] = dep[u] + 1, dfs(v, u);
    };
    dfs(1, 0);

    int maxid = 0;
    for (auto &v : bac)
        for (auto [y, id] : v)
            maxid = std::max(maxid, id);
    Vec<bool> dead(maxid + 1, false);

    std::function<std::map<int, Vec<int>>(int, int)> collect = [&](int u, int p) {
        std::map<int, Vec<int>> m;
        for (auto [y, id] : bac[u])
            m[y + dep[u]].push_back(id);
        for (int v : e[u])
            if (v != p)
                for (auto &[k, ids] : collect(v, u))
                    for (int id : ids)
                        m[k].push_back(id);
        for (auto &[k, ids] : m)
            if ((int)ids.size() >= 2)
                for (int id : ids)
                    dead[id] = true, ids.clear();
        return m;
    };
    collect(1, 0);
    return dead;
}

static void test_fuzz()
{
    std::mt19937 rng(20260814);
    for (int iter = 0; iter < 300; ++iter)
    {
        int n = 1 + (int)(rng() % 30);
        Vec<Vec<int>> e(n + 1);
        Vec<int> par(n + 1, 0), dep(n + 1, 0);
        for (int u = 2; u <= n; ++u)
        {
            par[u] = 1 + (int)(rng() % (u - 1));
            e[u].push_back(par[u]);
            e[par[u]].push_back(u);
        }
        for (int u = 2; u <= n; ++u)
            dep[u] = dep[par[u]] + 1;

        Vec<Vec<pii>> bac(n + 1);
        Vec<int> tdep_of;
        int id = 0;
        for (int u = 1; u <= n && id <= n; ++u)
        {
            int cnt = (int)(rng() % 3);
            for (int j = 0; j < cnt && id <= n; ++j)
            {
                int t = (int)(rng() % (dep[u] + 1)); // 目标深度 ∈ [0, dep[u]]
                bac[u].push_back({t - dep[u], id});
                tdep_of.push_back(t);
                ++id;
            }
        }

        DSU d(n, n, e, bac); // m = n：dead 大小覆盖所有 id
        d.init(1, 0, 0);
        mmii res = d.dfs_dsu(1, 0);

        Vec<bool> exp = brute_dead(n, e, bac);
        for (int i = 0; i < id; ++i)
            CHECK((bool)d.dead[i] == (bool)exp[i]);

        // 返回值的两个不变量：
        //  1) 每个 key 至多出现一次；2) 存活边的 (目标深度, id) 恰好一一对应
        int surv = 0;
        for (int i = 0; i < id; ++i)
            if (!exp[i])
                ++surv;
        CHECK((int)res.size() == surv);
        for (auto &[k, v] : res)
        {
            CHECK(res.count(k) == 1);
            CHECK(k == tdep_of[v]);
            CHECK(!d.dead[v]);
        }
    }
}

// ---------- main ----------

int main()
{
    test_kill();
    test_wash();
    test_init();
    test_dfs_chain();
    test_dfs_branches();
    test_dfs_self_dup();
    test_dfs_light_dup();
    test_run();
    test_samples();
    test_fuzz();

    std::cout << (g_failed ? "FAILED" : "ALL OK") << ": " << g_checks - g_failed
              << "/" << g_checks << " checks passed" << std::endl;
    return g_failed ? 1 : 0;
}
