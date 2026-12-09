// 解 x^2 = a (mod p), p 是質數, 1 <= a < p
// 有解回傳 true, 兩根 x, y (x + y = p), O(log^2 p)
// 需要 MillerRabin 的 mul, mypow
void calcH(long long &t, long long &h,
           const long long p) {
  long long tmp = p - 1;
  for (t = 0; (tmp & 1) == 0; tmp /= 2) t++; h = tmp;
}
bool solve(long long a, long long p, long long &x,
           long long &y) {
  if (p == 2) { x = y = 1; return true; }
  long long p2 = p / 2, tmp = mypow(a, p2, p);
  if (tmp == p - 1) return false;
  if ((p + 1) % 4 == 0) {
    x = mypow(a, (p + 1) / 4, p); y = p - x;
    return true;
  } else {
    long long t, h, b, pb; calcH(t, h, p);
    if (t >= 2) {
      do { b = rand() % (p - 2) + 2;
      } while (mypow(b, p / 2, p) != p - 1);
      pb = mypow(b, h, p);
    } long long s = mypow(a, h / 2, p);
    for (int step = 2; step <= t; step++) {
      long long ss = mul(mul(s, s, p), a, p);
      for (int i = 0; i < t - step; i++)
        ss = mul(ss, ss, p);
      if (ss + 1 == p) s = mul(s, pb, p);
      pb = mul(pb, pb, p);
    } x = mul(s, a, p); y = p - x;
  } return true;
}
