#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
編譯指令: g++ -std=c++20 -w -Wfatal-errors -Wall -Wshadow -fsanitize=undefined

// Pragma Optimization (8BQube)
#pragma GCC optimize("Ofast,no-stack-protector")
#pragma GCC optimize("no-math-errno,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4")
#pragma GCC target("popcnt,abm,mmx,avx,arch=skylake")
__builtin_ia32_ldmxcsr(__builtin_ia32_stmxcsr()|0x8040)

// 快速IO (沒有 fread_unlocked 就改 fread)
ios::sync_with_stdio(false), cin.tie(nullptr);
inline char readchar() {
  static const size_t bufsize = 65536;
  static char buf[bufsize];
  static char *p = buf, *end = buf;
  if (p == end) end = buf + fread_unlocked(buf, 1, bufsize, stdin), p = buf;
  return *p++;
}
inline int readint() {
  int x = 0, neg = 0; char c = readchar();
  while (c != '-' && (c < '0' || c > '9')) c = readchar();
  if (c == '-') neg = 1, c = readchar();
  while (c >= '0' && c <= '9') x = x * 10 + (c - '0'), c = readchar();
  return neg ? -x : x;
}

// 開檔
freopen("input.txt", "r", stdin);
freopen("output.txt", "w", stdout);

mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
int randint(int lb, int ub)
{ return uniform_int_distribution<int>(lb, ub)(gen); }

#define SECs ((double)clock() / CLOCKS_PER_SEC)

struct KeyHasher {
	size_t operator()(const Key& k) const {
		return k.first + k.second * 100000;
}	};
typedef unordered_map<Key,int,KeyHasher> map_t;

__builtin_popcountll    // 二進位有幾個1 (記得這是long long)
__builtin_clzll         // 左起第一個1之前0的個數
__builtin_parityll      // 1的個數的奇偶性
__builtin_mul_overflow(a,b,&h) // a*b是否溢位,h = a * b;
__builtin_add_overflow(a,b,&h) 

// pbds
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/priority_queue.hpp>
using namespace __gnu_pbds;
template<class T> using ordered_set = tree<T,
  null_type, less<T>, rb_tree_tag,
  tree_order_statistics_node_update>;
// s.find_by_order(k): 第k小 iterator (0-base)
// s.order_of_key(x):  嚴格小於x的個數
// multiset: 存 pair<T,int>{x, id}
template<class K, class V>
using ht = gp_hash_table<K, V>; // 快的map
template<class T, class C = less<T>>
using heap = __gnu_pbds::priority_queue<T, C,
  pairing_heap_tag>; // 預設 max heap
// a.join(b): 合併, b變空
// auto it = a.push(x); a.modify(it, y);
