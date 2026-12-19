#include <algorithm>
#include <compare>
#include <functional>
#include <iostream>
#include <tuple>
#include <vector>

template <typename T>
using Vec = std::vector<T>;

using CallBack = std::function<void(void)>;

struct Ev {
    int time, priority;
    CallBack cb;
    Ev() = default;
    Ev(int t, int p, CallBack cb_) : time(t), priority(p), cb(cb_) {}
    friend const auto operator<=>(const Ev& lhs, const Ev& rhs) {
        return std::tie(lhs.time, lhs.priority) <=> std::tie(rhs.time, rhs.priority);
    }
};

struct Note {
    int t, len, i, l;
    friend const auto operator<=>(const Note& lhs, const Note& rhs) {
        return lhs.t <=> rhs.t;
    }
};

enum Stat {
    Waiting,
    Completed,
    PHolding,
    GHolding,
    Missed
};

bool isHolding(Stat s) { return s == PHolding || s == GHolding; }

int main(void) {
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int L, n, m, P, G, F;
    cin >> L >> n >> m >> P >> G >> F;

    long long score = 0;
    int combo = 0, max_combo = 0;

    Vec<Ev> bus;
    Vec<Vec<Note>> tracks(n + 1);
    Vec<Stat> stat(n + 1, Waiting);

    auto update = [&](int i, int l, char j) -> void {
        if (j == 'M') return combo = 0, stat[i] = Missed, void();
        max_combo = std::max(max_combo, ++combo);
        score += j == 'P' ? 300 : 100;
        stat[i] = Completed;
        tracks[l].pop_back();
    };

    for (int i = 1; i <= n; ++i) {
        int t, l, k, len;
        cin >> t >> l >> k >> len;

        tracks[l].push_back({t, len, i, l});

        bus.push_back(Ev(t + G, 'c', [&, i, l]() {
            if (stat[i] == Waiting) update(i, l, 0);
        }));

        if (k == 0) continue;

        if (F == 1) {
            bus.push_back(Ev(t + len + G, 'c', [&, i, l]() {
                if (isHolding(stat[i])) update(i, l, 0);
            }));
        }
        else {
            bus.push_back(Ev(t + len, 'b', [&, i, l]() {
                if (isHolding(stat[i])) update(i, l, )
            }));
        }
    }

    for (int i = 1; i <= m; ++i) {
        char op;
        cin >> op;
        if (op == 'B') {
            int s, l;
            cin >> s >> l;
            bus.push_back(Ev(s, 'a', [&, s, l]() {
                auto [t, len, i, _] = tracks[l].back();
                if (stat[i] != Waiting || s < t - G) return;
                if (len != 0) update(i, l, 0);
                stat[i] = Completed;
                ++combo;
                score += abs(s - t) <= P ? 300 : 100;
            }));
        } else if (op == 'P') {
            int s, l;
            cin >> s >> l;
            bus.push_back(Ev(s, 'a', [&, s, l]() {
                auto [t, len, i, _] = tracks[l].back();
                if (stat[i] != Waiting || s < t - G) return;
                if (len == 0) {
                    stat[i] = Completed;
                    ++combo;
                    score += abs(s - t) <= P ? 300 : 100;
                } else
                    stat[i] = abs(s - t) <= P ? PHolding : GHolding;
            }));
        } else if (op == 'R') {
            int s, l;
            cin >> s >> l;
            bus.push_back(Ev(s, 'a', [&, s, l]() {
                auto [t, len, i, _] = tracks[l].back();
                if (!isHolding(stat[i])) return;

            }));
        }
    }
}