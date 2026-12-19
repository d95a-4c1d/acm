# 构造算法详解

## 核心思路
给定一个需要重排的区间 `[ansl, ansr]`，我们需要将其重排成beautiful字符串，同时满足：
1. `s[ansl-1] != s[ansl]`（左边界约束）
2. `s[ansr+1] != s[ansr]`（右边界约束）

## 构造策略（三层fallback）

### 第一层：预确定首尾字符（最优解）
```cpp
// 尝试确定首尾字符，避免边界冲突
for (int fi = 0; fi < 3 && !found; ++fi) {
    char first = colors[fi];  // 尝试三个颜色作为首字符
    if (first == lc) continue;  // 不能等于左边界
    
    for (int li = 0; li < 3 && !found; ++li) {
        char last = colors[li];  // 尝试三个颜色作为尾字符
        if (last == rc) continue;  // 不能等于右边界
        if (first == last && cnt[first] < 2) continue;  // 首尾相同时需要至少2个
        
        // 确认首尾后，填充中间部分
        // 中间部分：不能与前一个相同，且在接近结尾时避免与尾字符相同
        for (int i = 1; i < m-1; ++i) {
            bool is_pre_last = (i == m-2);
            for (int ci = 0; ci < 3; ++ci) {
                char c = colors[ci];
                if (c == prev) continue;  // 不能与前一个相同
                if (is_pre_last && c == last) continue;  // 倒数第二个不能等于尾
                // 选择剩余数量最多的颜色
                if (rem[c] > best_cnt) {
                    best = c;
                    best_cnt = rem[c];
                }
            }
        }
    }
}
```

### 第二层：简单贪心填充（次优解）
如果无法确定首尾，则：
- 左边界固定，逐个字符填充
- 每次选择剩余数量最多的可用颜色
- 最后一个字符特处理（不能等于右边界）

```cpp
// 简单贪心：从左到右填充
char prev = lc;  // 前一个字符（初始为左边界）
for (int i = 0; i < m; ++i) {
    bool is_last = (i == m-1);
    char best = 0;
    int best_cnt = -1;
    
    for (int ci = 0; ci < 3; ++ci) {
        char c = colors[ci];
        if (rem[c] == 0) continue;  // 没有剩余
        if (c == prev) continue;     // 不能与前一个相同
        if (is_last && c == rc) continue;  // 最后一个不能等于右边界
        
        // 选择剩余数量最多的颜色
        if (rem[c] > best_cnt) {
            best = c;
            best_cnt = rem[c];
        }
    }
    
    result[i] = best;
    rem[best]--;
    prev = best;
}
```

### 第三层：后修复（兜底方案）
如果前两层都失败：
1. 先完全忽略约束，生成任意beautiful序列
2. 检查并修复左边界冲突
3. 检查并修复右边界冲突

```cpp
// 1. 先随便生成一个beautiful序列
char prev = 0;
for (int i = 0; i < m; ++i) {
    char best = 0;
    int best_cnt = -1;
    for (int ci = 0; ci < 3; ++ci) {
        char c = colors[ci];
        if (rem[c] == 0) continue;
        if (c == prev) continue;
        if (rem[c] > best_cnt) {
            best = c;
            best_cnt = rem[c];
        }
    }
    result[i] = best;
    rem[best]--;
    prev = best;
}

// 2. 修复左边界
if (result[0] == lc) {
    for (int j = 1; j < m; ++j) {
        if (result[j] != lc && result[j] != result[1]) {
            // 交换 result[0] 和 result[j]
            swap(result[0], result[j]);
            // 检查交换后的合法性
            bool valid = true;
            for (int k = max(0, j-1); k <= min(m-2, j+1); ++k)
                if (result[k] == result[k+1])
                    valid = false;
            if (valid) break;
            // 交换回来
            swap(result[0], result[j]);
        }
    }
}

// 3. 修复右边界
if (result[m-1] == rc) {
    for (int j = m-2; j >= 0; --j) {
        if (result[j] != rc) {
            swap(result[m-1], result[j]);
            // 类似检查...
            if (valid) break;
            swap(result[m-1], result[j]);
        }
    }
}
```

## 关键技巧

### 1. 预处理统计
```cpp
int cnt[128] = {0};
for (int i = ansl; i <= ansr; ++i)
    ++cnt[(int)s[i]];
```
统计区间内各颜色数量，用于构造时决策。

### 2. 避免重复计算
```cpp
int rem[128];
memcpy(rem, cnt, sizeof(cnt));  // 复制一份，不影响原始统计
```
在尝试不同方案时，使用副本避免状态混乱。

### 3. 特殊情况处理
```cpp
if (m == 1) {
    result[0] = first;
    found = true;
    break;
}
```
单字符特处理，简化逻辑。

## 为什么三层策略有效？

1. **第一层**：找到最优解，区间最短
2. **第二层**：次优解，适用于第一层无法确定的情况
3. **第三层**：保证总能找到解（前提：二分查找已确认可行）

三层策略确保了：
- **正确性**：三层都失败时输出"Impossible"
- **最优性**：优先尝试短区间、确定性方案
- **鲁棒性**：兜底方案避免极端情况WA

## 构造过程示例

输入：`s = "CCWC"`，区间[1,4]（重排整个字符串）

1. **统计**：C:3, W:1, P:0
2. **左边界**：s[0]='$'（无约束）
3. **右边界**：s[5]='$'（无约束）

### 第一层尝试：
- 首字符尝试'C'，尾字符尝试'W' → 不行（C+W=4，但只有4个字符）
- 首字符'C'，尾字符'C' → 需要2个C，但首尾已用2个，剩下1C1W无法beautiful
- 首字符'W'，尾字符'C' → 首字符W只有1个，不够

### 第二层尝试：
- 首字符选C（最多），然后W（避免相邻），然后C（剩余2个）→ "CWCW"

验证：
- 左边界'$' != 'C' ✓
- 右边界'$' != 'W' ✓
- 内部：C≠W, W≠C ✓
- 使用颜色：C:2, W:2（但实际只有3C1W）❌

### 第三层修复：
1. 生成"CWCW"（不够用）
2. 调整为"CWCC"（WA，相邻C）
3. 最终解："WCWC"（beautiful且使用正确数量）
