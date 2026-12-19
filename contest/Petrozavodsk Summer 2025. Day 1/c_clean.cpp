#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <unordered_map>

namespace {
using State = std::array<int, 3>;

struct StateHash {
    std::size_t operator()(const State& state) const {
        std::uint64_t hash = 0;
        for (int value : state) {
            hash ^= static_cast<std::uint64_t>(value) + 0x9e3779b97f4a7c15ULL
                    + (hash << 6) + (hash >> 2);
        }
        return static_cast<std::size_t>(hash);
    }
};

struct Bounds {
    int exact = -1;
    int lower = 0;
};

class Solver {
public:
    int minimum_cost(State state) {
        std::sort(state.begin(), state.end());
        return solve(state, binary_cost(state) + 1);
    }

private:
    std::unordered_map<State, Bounds, StateHash> memo_;

    static int binary_cost(const State& state) {
        int result = 0;
        for (int value : state) {
            result += __builtin_popcount(static_cast<unsigned int>(value));
        }
        return result;
    }

    // Return min(cap, optimum). Only values strictly below cap are exact.
    int solve(const State& state, int cap) {
        if (cap <= 0 || state[2] == 0) {
            return 0;
        }

        int lower = 0;
        for (int value : state) {
            lower += value != 0;
        }
        const auto found = memo_.find(state);
        if (found != memo_.end()) {
            if (found->second.exact >= 0) {
                return std::min(cap, found->second.exact);
            }
            lower = std::max(lower, found->second.lower);
        }
        if (lower >= cap) {
            return cap;
        }

        int best = std::min(cap, binary_cost(state));
        // A divisor greater than the largest component finishes immediately.
        best = std::min(best, state[0] + state[1] + state[2]);

        for (int left = 2; left <= state[2] && best > lower;) {
            State next{};
            int right = state[2];
            for (int i = 0; i < 3; ++i) {
                next[i] = state[i] / left;
                if (next[i] != 0) {
                    right = std::min(right, state[i] / next[i]);
                }
            }

            // All three quotients are constant on [left, right].
            // The remainder sum decreases there, so use only right.
            int immediate = 0;
            int next_lower = 0;
            for (int i = 0; i < 3; ++i) {
                immediate += state[i] - right * next[i];
                next_lower += next[i] != 0;
            }
            if (immediate + next_lower < best) {
                best = std::min(best, immediate + solve(next, best - immediate));
            }
            left = right + 1;
        }

        // Recursion can rehash memo_, so acquire the entry only now.
        Bounds& bounds = memo_[state];
        if (best < cap) {
            bounds.exact = best;
        } else {
            bounds.lower = std::max(bounds.lower, cap);
        }
        return best;
    }
};
}  // namespace

int minimum_cost(int a, int b, int c) {
    Solver solver;
    return solver.minimum_cost({a, b, c});
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    State state{};
    if (std::cin >> state[0] >> state[1] >> state[2]) {
        std::cout << minimum_cost(state[0], state[1], state[2]) << '\n';
    }
}
