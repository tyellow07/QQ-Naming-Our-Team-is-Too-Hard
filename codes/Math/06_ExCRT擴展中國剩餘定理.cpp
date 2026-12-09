// x = a[i] (mod m[i]), 回傳最小非負解, 無解 -1
// 0 <= a[i] < m[i], lcm 要在 long long 內
using i128 = __int128;
i128 exgcd(i128 a, i128 b, i128 &x, i128 &y) {
  if (b == 0) return x = 1, y = 0, a;
  i128 g = exgcd(b, a % b, y, x);
  y -= a / b * x;
  return g;
}
long long excrt(const vector<long long> &a,
                const vector<long long> &m) {
  i128 r = a[0], M = m[0]; // 目前 x = r (mod M)
  for (int i = 1; i < (int)a.size(); i++) {
    i128 x, y, g = exgcd(M, m[i], x, y), d = a[i] - r;
    if (d % g) return -1;
    i128 t = m[i] / g; // 解 M * k = d (mod m[i])
    x = (x * (d / g) % t + t) % t;
    r += M * x, M *= t;
  }
  return r;
}