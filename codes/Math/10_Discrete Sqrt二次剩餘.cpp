// 解 x^2 = a (mod p), p 是質數, 1 <= a < p
// 有解回傳 true, 兩根 x, y (x + y = p), O(log^2 p)
// 需要 MillerRabin 的 mul, mypow
bool solve(long long a, long long p, long long &x,
           long long &y) {
  if (p == 2) { x = y = 1; return true; }
  if (mypow(a, p / 2, p) == p - 1) return false;
  if (p % 4 == 3) {
    x = mypow(a, (p + 1) / 4, p), y = p - x;
    return true;
  }
  long long h = p - 1; int t = 0; // p - 1 = h * 2^t
  while (h % 2 == 0) h /= 2, t++;
  long long b = 2; // 找一個非二次剩餘 b
  while (mypow(b, p / 2, p) != p - 1) b++;
  long long pb = mypow(b, h, p);
  long long s = mypow(a, h / 2, p);
  for (int step = 2; step <= t; step++) {
    long long ss = mul(mul(s, s, p), a, p);
    for (int i = 0; i < t - step; i++)
      ss = mul(ss, ss, p);
    if (ss + 1 == p) s = mul(s, pb, p);
    pb = mul(pb, pb, p);
  }
  x = mul(s, a, p), y = p - x;
  return true;
}