#include <iostream>
#include <vector>
using namespace std;

struct SegmentTreeNode {
    int start, end;
    int maxConsecutiveOnes;  // Maximum consecutive ones in this range
};

class SegmentTree {
public:
    SegmentTree(const vector<int>& nums) {
        n = nums.size();
        tree.resize(4 * n);
        buildTree(nums, 0, 0, n - 1);
    }

    void update(int type, int l, int r) {
        if (type == 0) {
            updateRange(0, l, r, 0);
        } else if (type == 1) {
            updateRange(1, l, r, 0);
        } else if (type == 2) {
            flipRange(l, r, 0);
        }
    }

    int query(int type, int l, int r) {
        if (type == 3) {
            return countOnes(0, l, r);
        } else if (type == 4) {
            return getMaxConsecutiveOnes(0, l, r);
        }
        return -1;  // Invalid operation type
    }

private:
    int n;
    vector<SegmentTreeNode> tree;

    // Builds the segment tree
    void buildTree(const vector<int>& nums, int node, int start, int end) {
        tree[node].start = start;
        tree[node].end = end;
        
        if (start == end) {
            tree[node].maxConsecutiveOnes = nums[start];
        } else {
            int mid = (start + end) / 2;
            buildTree(nums, 2 * node + 1, start, mid);
            buildTree(nums, 2 * node + 2, mid + 1, end);
            tree[node].maxConsecutiveOnes = max(tree[2 * node + 1].maxConsecutiveOnes,
                                                tree[2 * node + 2].maxConsecutiveOnes);
        }
    }

    // Updates the range with value according to operation type
    void updateRange(int type, int l, int r, int node) {
        if (tree[node].start > r || tree[node].end < l) {
            return;
        }

        if (tree[node].start >= l && tree[node].end <= r) {
            if (type == 0) {
                tree[node].maxConsecutiveOnes = 0;
            } else if (type == 1) {
                tree[node].maxConsecutiveOnes = tree[node].end - tree[node].start + 1;
            }
            return;
        }

        updateRange(type, l, r, 2 * node + 1);
        updateRange(type, l, r, 2 * node + 2);

        tree[node].maxConsecutiveOnes = max(tree[2 * node + 1].maxConsecutiveOnes,
                                            tree[2 * node + 2].maxConsecutiveOnes);
    }

    // Flips the range of values from 0 to 1 and vice versa
    void flipRange(int l, int r, int node) {
        if (tree[node].start > r || tree[node].end < l) {
            return;
        }

        if (tree[node].start >= l && tree[node].end <= r) {
            tree[node].maxConsecutiveOnes = tree[node].end - tree[node].start + 1 -
                                            tree[node].maxConsecutiveOnes;
            return;
        }

        flipRange(l, r, 2 * node + 1);
        flipRange(l, r, 2 * node + 2);

        tree[node].maxConsecutiveOnes = max(tree[2 * node + 1].maxConsecutiveOnes,
                                            tree[2 * node + 2].maxConsecutiveOnes);
    }

    // Counts the number of ones in the range
    int countOnes(int node, int l, int r) {
        if (tree[node].start > r || tree[node].end < l) {
            return 0;
        }

        if (tree[node].start >= l && tree[node].end <= r) {
            return tree[node].maxConsecutiveOnes;
        }

        return countOnes(2 * node + 1, l, r) + countOnes(2 * node + 2, l, r);
    }

    // Gets the maximum consecutive ones in the range
    int getMaxConsecutiveOnes(int node, int l, int r) {
        if (tree[node].start > r || tree[node].end < l) {
            return 0;
        }

        if (tree[node].start >= l && tree[node].end <= r) {
            return tree[node].maxConsecutiveOnes;
        }

        int leftMax = getMaxConsecutiveOnes(2 * node + 1, l, r);
        int rightMax = getMaxConsecutiveOnes(2 * node + 2, l, r);

        return max(leftMax, rightMax);
    }
};

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    SegmentTree segmentTree(nums);

    int type, l, r;
    for (int i = 0; i < m; i++) {
        cin >> type >> l >> r;
        if (type >= 0 && type <= 2) {
            segmentTree.update(type, l, r);
        } else if (type == 3) {
            cout << segmentTree.query(type, l, r) << endl;
        } else if (type == 4) {
            cout << segmentTree.query(type, l, r) << endl;
        }
    }

    return 0;
}
