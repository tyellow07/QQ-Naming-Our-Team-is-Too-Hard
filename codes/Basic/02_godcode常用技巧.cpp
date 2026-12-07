// Ofast 優化 (含 fast-math, 浮點數可能不精確)
#pragma GCC optimize("Ofast,no-stack-protector")
// 數學函式不設 errno, 展開迴圈
#pragma GCC optimize("no-math-errno,unroll-loops")
// 允許用 SSE 指令
#pragma GCC target("sse,sse2,sse3,ssse3,sse4")
// 允許用 popcnt, AVX (judge 的 CPU 不支援會 RE)
#pragma GCC target("popcnt,abm,mmx,avx,arch=skylake")
// 寫在 main 裡: 太接近 0 的浮點數直接當 0, 比較快
__builtin_ia32_ldmxcsr(
    __builtin_ia32_stmxcsr() | 0x8040);

// 開檔: 從 input.txt 讀, 輸出到 output.txt
freopen("input.txt", "r", stdin);
freopen("output.txt", "w", stdout);

// 亂數產生器 (要 64 位元的亂數改用 mt19937_64)
mt19937 gen(chrono::steady_clock::now()
    .time_since_epoch().count());
// 回傳 [l, r] 的隨機整數
int randint(int l, int r) {
  return uniform_int_distribution<int>(l, r)(gen);
}

// 程式目前跑了幾秒 (卡時間用)
#define SECs ((double)clock() / CLOCKS_PER_SEC)

// pair 當 unordered_map 的 key: 要自己寫 hash
typedef pair<int, int> Key;
struct KeyHasher {
  size_t operator()(const Key& k) const {
    return k.first + k.second * 100000;
  }
};
typedef unordered_map<Key, int, KeyHasher> map_t;

// 自訂比較: 寫好 operator< 就能直接 sort, set, map
struct Node {
  int a, b;
  // a 小的在前, a 一樣時 b 大的在前
  bool operator < (const Node& o) const {
    return a != o.a ? a < o.a : b > o.b;
  }
};
// 比較 struct: set<int, Cmp>, priority_queue 用
struct Cmp {
  bool operator()(int x, int y) const { return x > y; }
};
// priority_queue 是 cmp(x, y) 為 true 時 y 先出,
// 和 sort 相反: 這裡 Cmp 讓小的先出
// priority_queue<int, vector<int>, Cmp> pq;
// lambda 寫法 (寫在 main 裡):
// sort(v.begin(), v.end(), [&](int x, int y) {
//   return w[x] < w[y]; });
// auto cmp = [&](int x, int y) { return w[x] > w[y]; };
// priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
// 注意: 相等時一定要回傳 false (不能寫 <=), 否則 RE

// 加減乘除: 分數 (分母恆正, 已約分), - * / 照 + 寫
struct Frac {
  long long p, q;
  Frac(long long _p = 0, long long _q = 1) {
    long long g = gcd(_p, _q);
    if (_q < 0) g = -g;
    p = _p / g, q = _q / g;
  }
  Frac operator + (Frac o) const {
    return Frac(p * o.q + o.p * q, q * o.q);
  }
  Frac operator - () const { return Frac(-p, q); } // 負號
  Frac& operator += (Frac o) { return *this = *this + o; }
  bool operator < (Frac o) const {
    return p * o.q < o.p * q;
  }
};

// x 的二進位有幾個 1 (ll 結尾的是 long long 版)
__builtin_popcountll(x)
// x 從最高位往下數, 第一個 1 前面有幾個 0 (x != 0)
__builtin_clzll(x)
// x 的 1 的個數是奇數回傳 1, 偶數回傳 0
__builtin_parityll(x)
// a * b 溢位回傳 true, 結果存在 h
__builtin_mul_overflow(a, b, &h)
// a + b 溢位回傳 true, 結果存在 h
__builtin_add_overflow(a, b, &h)

// pbds: 可以查第 k 小和排名的 set
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
// 不可重複 (set)
template<class T> using ordered_set =
  tree<T, null_type, less<T>, rb_tree_tag,
  tree_order_statistics_node_update>;
// 可重複 (multiset): 存 {值, 每次都不同的編號}
template<class T> using ordered_multiset =
  tree<pair<T, int>, null_type, less<pair<T, int>>,
  rb_tree_tag, tree_order_statistics_node_update>;
// s.find_by_order(k): 第 k 小的 iterator (0-base)
// s.order_of_key(x):  嚴格小於 x 的個數
// multiset 用法 (刪除時 x 要存在):
// 插入 x: ms.insert({x, t++});
// 刪 x: ms.erase(ms.lower_bound({x, INT_MIN}));
// 小於 x 的個數: ms.order_of_key({x, INT_MIN});
// 第 k 小: ms.find_by_order(k)->first;
