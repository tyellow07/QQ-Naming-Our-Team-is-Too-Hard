// abc -> @a@b@c@ (s 要開 2 * len + 1), O(n)
// z[i]: 以 i 為中心的半徑, 原字串迴文長度 z[i] - 1
void z_value_pal(char* s, int len, int* z) {
  len = (len << 1) + 1;
  for (int i = len - 1; i >= 0; i--)
    s[i] = i & 1 ? s[i >> 1] : '@';
  z[0] = 1;
  for (int i = 1, l = 0, r = 0; i < len; i++) {
    z[i] = i < r ? min(z[l + l - i], r - i) : 1;
    while (i - z[i] >= 0 && i + z[i] < len &&
           s[i - z[i]] == s[i + z[i]])
      ++z[i];
    if (i + z[i] > r)
      l = i, r = i + z[i];
  }
}