// __int128 (= __int128_t): 約 ±1.7e38, 最多 39 位數
// 無號版 __uint128_t; 只有 64 位元的 g++/clang 有
// cin/cout/scanf/printf 都不能直接讀寫 __int128
// 方法 1: 上面 FastIO 的 read/write 可以直接用
//   __int128 x; read(x); write(x);
// 方法 2: 多載 >> 和 <<, 就能和 cin/cout 一起用
//   __int128 x; cin >> x; cout << x << '\n';
istream &operator>>(istream &is, __int128 &x) {
  string s;
  if (!(is >> s)) return is; // 讀失敗時 x 不變
  bool neg = s[0] == '-';
  x = 0; // 負數往負的方向累加, 最小值也不會溢位
  for (int i = neg; i < (int)s.size(); i++)
    x = x * 10 + (neg ? '0' - s[i] : s[i] - '0');
  return is;
}
ostream &operator<<(ostream &os, __int128 x) {
  string s;
  bool neg = x < 0;
  do {
    int d = x % 10; // x < 0 時 d <= 0
    s += char('0' + (neg ? -d : d));
    x /= 10;
  } while (x);
  if (neg) s += '-';
  return os << string(s.rbegin(), s.rend());
}
// 常數: 沒有 128 位元的字面值, 要先轉型再算
//   __int128 big = (__int128)1 << 100;
//   __int128 p = (__int128)a * b; // a, b: long long
// to_string 不支援; abs, gcd, hash 要 -std=gnu++17
// (嚴格的 -std=c++17/20 會編譯錯誤), 不行就自己寫
