// 要用 unsigned: signed 左移負數是 UB, 而且算術右移
// 會讓結果不是 1-1
typedef unsigned long long ull;
const ull mask = chrono::steady_clock::now()
                     .time_since_epoch().count();
// 64 位元用 13 7 17 (32 位元用 13 17 5)
ull shift(ull x) { // 1-1
  x ^= x << 13;
  x ^= x >> 7;
  x ^= x << 17;
  x ^= mask;
  return x;
}
