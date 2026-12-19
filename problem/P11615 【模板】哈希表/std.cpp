#include <bits/stdc++.h>
#include <immintrin.h>
#include <sys/mman.h>
using namespace std;
using ull = unsigned long long;
using uint = unsigned int;
#pragma GCC target("ssse3")
#ifndef MADV_POPULATE_WRITE
#define MADV_POPULATE_WRITE 23
#endif

class FastInput{
    alignas(16) unsigned char shuffle[17][16];
    static const uint SIZE = 1 << 20;
    unsigned char buffer[SIZE + 64];
    unsigned char *p = buffer, *end = buffer;
    inline void refill(){
        size_t remain = end - p;
        memmove(buffer, p, remain);
        size_t got = fread(buffer + remain, 1, SIZE - remain, stdin);
        p = buffer;
        end = buffer + remain + got;
        memset(end, 0, 64);
    }
    inline void skip_space(){
        for(;;){
            if(p == end){
                refill();
            }else if(*p > ' '){
                return;
            }else{
                p++;
            }
        }
    }
    static inline ull parse16(__m128i raw){
        __m128i d = _mm_sub_epi8(raw, _mm_set1_epi8('0'));
        __m128i pairs = _mm_maddubs_epi16(d, _mm_set1_epi16(0x010a));
        __m128i fours = _mm_madd_epi16(pairs, _mm_set1_epi32(0x00010064));
        __m128i eights = _mm_madd_epi16(_mm_packs_epi32(fours, _mm_setzero_si128()), _mm_set1_epi32(0x00012710));
        ull q = (ull)_mm_cvtsi128_si64(eights);
        return (ull)(uint)q * 100000000ULL + (q >> 32);
    }
public:
    FastInput(){
        for(uint n = 0; n <= 16; n++){
            for(uint j = 0; j < 16; j++){
                shuffle[n][j] = (j + n >= 16 ? j + n - 16 : 128);
            }
        }
    }
    __attribute__((always_inline)) inline ull number(){
        if(*p == '0'){
            do{
                p++;
                if(p == end){
                    refill();
                }
            }while(*p == '0');
            if(end - p < 48){
                refill();
            }
            if(*p < '0'){
                p++;
                return 0;
            }
        }
        ull x = 0;
        __m128i raw = _mm_loadu_si128((const __m128i*)p);
        uint mask = (uint)_mm_movemask_epi8(_mm_cmplt_epi8(raw, _mm_set1_epi8('0')));
        if(mask == 0){
            x = parse16(raw);
            p += 16;
            uint w;
            memcpy(&w, p, 4);
            uint stops = (w - 0x30303030U) & 0x80808080U;
            uint len = (stops ? __builtin_ctz(stops) / 8 : 4);
            ull digits = ((ull)(w - 0x30303030U) & ((1ULL << (8 * len)) - 1)) << (8 * (4 - len));
            digits = (digits * 10 + (digits >> 8)) & 0x00ff00ffULL;
            digits = (digits * 100 + (digits >> 16)) & 0xffffULL;
            static const uint power[5] = {1, 10, 100, 1000, 10000};
            x = x * power[len] + digits;
            p += len + 1;
            return x;
        }else{
            uint len = __builtin_ctz(mask);
            __m128i d = _mm_sub_epi8(raw, _mm_set1_epi8('0'));
            __m128i aligned = _mm_shuffle_epi8(d, _mm_load_si128((const __m128i*)shuffle[len]));
            x = parse16(_mm_add_epi8(aligned, _mm_set1_epi8('0')));
            p += len + 1;
            return x;
        }
        while(*p >= '0'){
            x = x * 10 + (*p - '0');
            p++;
        }
        p++;
        return x;
    }
    inline ull read(){
        if(end - p < 24){
            refill();
        }
        if(*p <= ' '){
            skip_space();
            if(end - p < 24){
                refill();
            }
        }
        return number();
    }
    __attribute__((always_inline)) inline void read_pair(ull &x, ull &y){
        if(end - p < 48){
            refill();
        }
        if(*p <= ' '){
            skip_space();
            if(end - p < 48){
                refill();
            }
        }
        x = number();
        if(*p <= ' '){
            skip_space();
            if(end - p < 24){
                refill();
            }
        }
        y = number();
    }
};

static FastInput in;
static inline ull mix(ull x){
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
// 相同key的记录始终按输入顺序保存。
struct Op{
    ull key, value;
    uint index;
}
__attribute__((packed))
;
static_assert(sizeof(Op) == 20 && sizeof(ull) == 8 && sizeof(uint) == 4);
static const uint B = 1U << 9;
static_assert(9 >= 1 && 9 <= 16 && 64 >= 2);
struct Block{
    Op a[64];
    uint next;
};
struct Bucket{
    ull last_key;
    Op *pos;
    uint left, count;
};
static_assert(sizeof(Bucket) == 24);
static Bucket state[B];
static const uint TABLE_SIZE = 1U << (24 - 9);
// pool[0]不存记录；偏移0可以安全地表示空槽。
static uint table[TABLE_SIZE];
static_assert(1024 > 0 && 1024 < (1U << 12));
struct PrefixSlot{
    ull key, value;
    bool used;
};
static PrefixSlot prefix_table[1U << 12];
static uint prefix_slots[1024];
static size_t pool_capacity, pool_ready;
static uint prepared_blocks;
// 只在新建数据块时检查水位，避免逐条操作触发缺页。
static inline void prepare_pool(Block *pool){
    size_t amount = min(pool_capacity - pool_ready, (size_t)(2U << 20));
    madvise((unsigned char*)pool + pool_ready, amount, MADV_POPULATE_WRITE);
    pool_ready += amount;
    prepared_blocks = (uint)(pool_ready / sizeof(Block));
}
static inline void append_operation(Block *pool, uint &blocks, ull &answer, ull z, ull y, uint index){
    Bucket &bucket = state[(uint)(z >> (64 - 9))];
    if(bucket.last_key == z){
        Op &prev = bucket.pos[-1];
        answer += (ull)index * prev.value;
        prev.value = y;
        return;
    }
    if(bucket.left == 0){
        if(blocks >= prepared_blocks){
            prepare_pool(pool);
        }
        Block *prev = (Block*)((unsigned char*)bucket.pos - sizeof(Op) * 64);
        prev->next = blocks;
        bucket.pos = pool[blocks].a;
        pool[blocks].next = 0;
        blocks++;
        bucket.left = 64;
    }
    *bucket.pos++ = {z, y, index};
    bucket.last_key = z;
    bucket.left--;
    bucket.count++;
}
static ull small_answer(const Op *a, uint n){
    ull result = 0;
    for(uint i = 1; i < n; i++){
        for(uint j = i; j > 0; j--){
            if(a[j - 1].key == a[i].key){
                result += (ull)a[i].index * a[j - 1].value;
                break;
            }
        }
    }
    return result;
}
// 哈希探测超出预算时，舍弃局部和并稳定分组重算。
static ull radix_answer(Op *a, Op *tmp, uint n, ull diff){
    if(n <= 64){
        return small_answer(a, n);
    }
    if(diff == 0){
        ull result = 0;
        for(uint i = 1; i < n; i++){
            result += (ull)a[i].index * a[i - 1].value;
        }
        return result;
    }
    uint varying = 64 - __builtin_clzll(diff);
    uint bits = min(11U, 31U - (uint)__builtin_clz(n));
    bits = min(bits, varying);
    uint shift = varying - bits;
    uint buckets = 1U << bits;
    uint count[2048], next[2048];
    memset(count, 0, buckets * sizeof(uint));
    for(uint i = 0; i < n; i++){
        count[(a[i].key >> shift) & (buckets - 1)]++;
    }
    uint end = 0;
    for(uint b = 0; b < buckets; b++){
        next[b] = end;
        end += count[b];
    }
    for(uint i = 0; i < n; i++){
        uint b = (a[i].key >> shift) & (buckets - 1);
        tmp[next[b]++] = a[i];
    }
    ull result = 0;
    uint begin = 0;
    for(uint b = 0; b < buckets; b++){
        uint len = count[b];
        if(len > 1){
            ull child_diff = 0;
            for(uint j = begin + 1; j < begin + len; j++){
                child_diff |= tmp[j].key ^ tmp[begin].key;
            }
            result += radix_answer(tmp + begin, a + begin, len, child_diff);
        }
        begin += len;
    }
    return result;
}
// 大块内存对齐2MiB；旧内核不支持POPULATE_WRITE时使用MAP_POPULATE。
static void *allocate_memory(size_t bytes, bool pool = false){
    const size_t huge = 2U << 20;
    size_t mapped = bytes;
    void *p;
    if(bytes >= huge){
        mapped = (bytes + huge - 1) & ~(huge - 1);
        void *raw = mmap(nullptr, mapped + huge, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if(raw == MAP_FAILED){
            return nullptr;
        }
        uintptr_t aligned = ((uintptr_t)raw + huge - 1) & ~(uintptr_t)(huge - 1);
        size_t prefix = aligned - (uintptr_t)raw;
        size_t suffix = huge - prefix;
        if(prefix != 0){
            munmap(raw, prefix);
        }
        if(suffix != 0){
            munmap((void*)(aligned + mapped), suffix);
        }
        p = (void*)aligned;
    }else{
        p = mmap(nullptr, mapped, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if(p == MAP_FAILED){
            return nullptr;
        }
    }
    madvise(p, mapped, MADV_HUGEPAGE);
    size_t first = pool ? min(bytes, (size_t)(2U << 20)) : bytes;
    if(madvise(p, first, MADV_POPULATE_WRITE) != 0){
        munmap(p, mapped);
        p = mmap(nullptr, mapped, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_POPULATE, -1, 0);
        if(p == MAP_FAILED){
            return nullptr;
        }
        madvise(p, mapped, MADV_HUGEPAGE);
        first = bytes;
    }
    if(pool){
        pool_capacity = bytes;
        pool_ready = first;
        prepared_blocks = (uint)(first / sizeof(Block));
    }
    return p;
}
static void release_memory(void *p, size_t bytes){
    if(bytes >= (2U << 20)){
        bytes = (bytes + (2U << 20) - 1) & ~(size_t)((2U << 20) - 1);
    }
    munmap(p, bytes);
}
int main(){
    uint n = (uint)in.read();
#ifdef P11615_TEST_SEED
    ull seed = P11615_TEST_SEED;
#else
    ull seed = mix((ull)chrono::steady_clock::now().time_since_epoch().count()
                   ^ (ull)(uintptr_t)&state);
#endif
    ull answer = 0;
    uint next_index = 1;
    uint prefix_count = 0;
    uint prefix_collisions = 0;
    ull pending_key = 0, pending_value = 0;
    for(; next_index <= n; next_index++){
        ull x, y;
        in.read_pair(x, y);
        ull z = mix(x + seed);
        uint pos = (uint)z & ((1U << 12) - 1);
        uint probes = 0;
        while(prefix_table[pos].used && prefix_table[pos].key != z){
            if(++probes == 32){
                break;
            }
            pos = (pos + 1) & ((1U << 12) - 1);
        }
        prefix_collisions += probes;
        if(probes == 32 || prefix_collisions > 4 * (next_index + 255U)){
            pending_key = z;
            pending_value = y;
            break;
        }
        PrefixSlot &slot = prefix_table[pos];
        if(slot.used){
            answer += (ull)next_index * slot.value;
            slot.value = y;
        }else{
            if(prefix_count == 1024){
                pending_key = z;
                pending_value = y;
                break;
            }
            slot = {z, y, true};
            prefix_slots[prefix_count++] = pos;
        }
    }
    if(next_index > n){
        printf("%llu\n", answer);
        return 0;
    }
    uint max_blocks = n / 64 + B + 2;
    size_t pool_bytes = (size_t)max_blocks * sizeof(Block);
    Block *pool = (Block*)allocate_memory(pool_bytes, true);
    if(pool == nullptr){
        return 1;
    }
    uint blocks = B + 1;
    for(uint b = 0; b < B; b++){
        ull sentinel = (ull)b << (64 - 9);
        pool[b + 1].a[0] = {sentinel, 0, 0};
        pool[b + 1].next = 0;
        state[b] = {sentinel, pool[b + 1].a + 1, 64 - 1, 1};
    }
    // 迁移前缀中各键的最后值，历史贡献已计入answer。
    for(uint j = 0; j < prefix_count; j++){
        const PrefixSlot &slot = prefix_table[prefix_slots[j]];
        append_operation(pool, blocks, answer, slot.key, slot.value, 0);
    }
    append_operation(pool, blocks, answer, pending_key, pending_value, next_index);
    next_index++;
    for(uint i = next_index; i <= n; i++){
        ull x, y;
        in.read_pair(x, y);
        ull z = mix(x + seed);
            append_operation(pool, blocks, answer, z, y, i);
    }
    for(uint b = 0; b < B; b++){
        uint count = state[b].count;
        if(count <= 1){
            continue;
        }
        uint m = 1;
        while(m < count * 2U && m < TABLE_SIZE){
            m <<= 1;
        }
        memset(table, 0, (size_t)m * sizeof(table[0]));
        ull local = 0;
        uint collision_budget = count * 4;
        bool failed = false;
        for(uint t = b + 1; t != 0 && !failed; t = pool[t].next){
            uint len = (pool[t].next == 0 ? 64 - state[b].left : 64);
            for(uint j = 0; j < len; j++){
                const Op &v = pool[t].a[j];
                uint p = (uint)v.key & (m - 1);
                uint probes = 0;
                while(table[p] != 0 && ((const Op*)((const unsigned char*)pool + table[p]))->key != v.key){
                    if(++probes == 32 || collision_budget-- == 0){
                        failed = true;
                        break;
                    }
                    p = (p + 1) & (m - 1);
                }
                if(failed){
                    break;
                }
                if(table[p] != 0){
                    local += (ull)v.index * ((const Op*)((const unsigned char*)pool + table[p]))->value;
                }
                table[p] = (uint)((const unsigned char*)&v - (const unsigned char*)pool);
            }
        }
        if(!failed){
            answer += local;
            continue;
        }
        Op *a = (Op*)allocate_memory((size_t)count * sizeof(Op));
        Op *tmp = (Op*)allocate_memory((size_t)count * sizeof(Op));
        if(a == nullptr || tmp == nullptr){
            return 1;
        }
        uint pos = 0;
        ull diff = 0;
        for(uint t = b + 1; t != 0; t = pool[t].next){
            uint len = (pool[t].next == 0 ? 64 - state[b].left : 64);
            for(uint j = 0; j < len; j++){
                a[pos++] = pool[t].a[j];
                diff |= pool[t].a[j].key ^ pool[b + 1].a[0].key;
            }
        }
        answer += radix_answer(a, tmp, count, diff);
        release_memory(tmp, (size_t)count * sizeof(Op));
        release_memory(a, (size_t)count * sizeof(Op));
    }
    printf("%llu\n", answer);
    release_memory(pool, pool_bytes);
    return 0;
}