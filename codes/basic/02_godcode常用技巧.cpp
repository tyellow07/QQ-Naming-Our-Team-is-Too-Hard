#pragma GCC optimize("Ofast,no-stack-protector")
#pragma GCC optimize("no-math-errno,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4")
#pragma GCC target("popcnt,abm,mmx,avx,arch=skylake")
__builtin_ia32_ldmxcsr(__builtin_ia32_stmxcsr()|0x8040)

// 開檔
freopen("input.txt", "r", stdin);
freopen("output.txt", "w", stdout);

mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
int randint(int lb, int ub)
{ return uniform_int_distribution<int>(lb, ub)(gen); }

#define SECs ((double)clock() / CLOCKS_PER_SEC)

typedef pair<int, int> Key;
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
using namespace __gnu_pbds;
// 去重 (set)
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
