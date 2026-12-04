#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
編譯指令: g++ -std=c++20 -w -Wfatal-errors -Wall -Wshadow -fsanitize=undefined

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
