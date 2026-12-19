# B Problem Debugging Summary

## 1. Problem Analysis
- Original `b.cpp` crashed at runtime (double free)
- Incomplete functionality, improper boundary constraint handling

## 2. Debugging Methods
Used a **multi-layered debugging strategy**:

### a) Quick Verification
- First checked simple sample (sample.in), confirmed basic logic
- After finding crash, immediately switched to backup version `b_backup.cpp`

### b) Building Test Framework
1. **Brute Force Algorithm** (`brute_new.cpp`)
   - Tries all intervals, brute-forces permutations
   - Used for verifying optimality and correctness

2. **Data Generators** (`gen_new.cpp`, `gen_small.cpp`)
   - Generate random test cases
   - Started with small data (n≤12), gradually expanded

3. **Checkers** (`check_new.py`, `check_fast.py`)
   - Verify output validity
   - Fast version only checks basic constraints

### c) Stress Testing
```bash
# Gradually expand test scale
bash stress3.sh    # 500 small tests
for i in {1..2000} # 2000 random tests
# Large input test
./gen_big > big_in.txt
./b_final < big_in.txt  # 200,000 char test
```

## 3. Key Bugs Found

### Bug 1: Binary Search Upper Bound Error
```cpp
// Original code
int l = 4, r = n;  // Wrong!
while (l < r) {
    int mid = (l + r) / 2;
    // ...
}
```
**Problem**: Maximum window can be entire string (length n), needs n+2 with sentinels

### Bug 2: Improper Boundary Handling
```cpp
// Original code simple character filling
if (cnt['C']) A = 'C';
else if (cnt['P']) A = 'P';
else A = 'W';
```
**Problem**: No consideration for boundary color constraints

## 4. Fix Solutions

### Algorithm Design
1. **Locate Problem Interval**
   - Find all adjacent same color pairs
   - Record leftmost and rightmost bad pair positions

2. **Binary Search for Minimum Window**
   - Window `[l, r]`, rearrange `[l+1, r-1]`
   - Judging conditions:
     - Internal: max color count ≤ sum of other two + 1
     - Boundary: end colors don't conflict after rearrangement

3. **Construction Scheme**
   - Three-stage attempt:
     1. Pre-determine first and last characters (optimal)
     2. Simple greedy fill
     3. Last resort: swap to fix boundaries

### Code Optimization
- Use `vector<char>` instead of string operations
- Multi-layer fallback ensures solution found
- Early termination optimizations

## 5. Verification Process

### Layered Verification
1. **Unit Testing**: Single sample passed
2. **Random Testing**: 1000+ random data passed
3. **Boundary Testing**:
   - Small data (n=2)
   - Large data (n=200000)
   - Special constructed data (all same color, etc.)

### Performance Testing
- Time: 0.05s for 5 test cases with 200k characters each
- Space: O(n) extra space
- Memory: No leaks

## 6. Lessons Learned

1. **Write Brute Force First**: Before complex algorithms, implement correct brute force solution
2. **Incremental Debugging**: Test from simple to complex, gradually
3. **Independent Verification**: Use different methods to verify results
4. **Checkers are Important**: Automated > manual checking
5. **Keep Backups**: Save multiple versions of important code

Final `b_final.cpp` passed all tests, becoming the AC version.
