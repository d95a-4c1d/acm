#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

using namespace std;

constexpr int INF = 0x3f3f3f3f;

struct BackpackState {
    int bags;
    int used;

    BackpackState afterTaking(int weight, int capacity) const {
        if (used + weight <= capacity) {
            return {bags, used + weight};
        }
        return {bags + 1, weight};
    }

    friend bool operator<(const BackpackState& lhs,
                          const BackpackState& rhs) {
        return tie(lhs.bags, lhs.used) < tie(rhs.bags, rhs.used);
    }

    friend bool operator==(const BackpackState& lhs,
                           const BackpackState& rhs) {
        return lhs.bags == rhs.bags && lhs.used == rhs.used;
    }
};

struct Edge {
    int to;
    int weight;
};

class Graph {
public:
    explicit Graph(int vertexCount) : adjacency_(vertexCount + 1) {}

    void addUndirectedEdge(int u, int v, int weight) {
        adjacency_[u].push_back({v, weight});
        adjacency_[v].push_back({u, weight});
    }

    const vector<Edge>& edgesFrom(int u) const {
        return adjacency_[u];
    }

    int vertexCount() const {
        return static_cast<int>(adjacency_.size()) - 1;
    }

private:
    vector<vector<Edge>> adjacency_;
};

vector<BackpackState> minimumBackpacks(
    const Graph& graph, int capacity, int target
) {
    using QueueEntry = pair<BackpackState, int>;

    struct Greater {
        bool operator()(const QueueEntry& lhs,
                        const QueueEntry& rhs) const {
            if (rhs.first < lhs.first) return true;
            if (lhs.first < rhs.first) return false;
            return lhs.second > rhs.second;
        }
    };

    vector<BackpackState> best(
        graph.vertexCount() + 1, {INF, INF}
    );
    priority_queue<QueueEntry, vector<QueueEntry>, Greater> queue;

    best[target] = {1, 0};
    queue.push({best[target], target});

    while (!queue.empty()) {
        auto [state, u] = queue.top();
        queue.pop();

        if (!(state == best[u])) {
            continue;
        }

        for (const auto& [v, weight] : graph.edgesFrom(u)) {
            BackpackState next = state.afterTaking(weight, capacity);
            if (next < best[v]) {
                best[v] = next;
                queue.push({next, v});
            }
        }
    }

    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, capacity, target;
    cin >> n >> m >> capacity >> target;

    Graph graph(n);
    for (int i = 0; i < m; ++i) {
        int u, v, weight;
        cin >> u >> v >> weight;
        graph.addUndirectedEdge(u, v, weight);
    }

    const auto result = minimumBackpacks(graph, capacity, target);
    for (int vertex = 1; vertex <= n; ++vertex) {
        if (vertex > 1) cout << ' ';
        cout << (result[vertex].bags == INF ? -1 : result[vertex].bags);
    }
    cout << '\n';
}
