// getchar/putchar 快讀快寫, 可讀寫 __int128
// 不要和關掉同步的 cin/cout 混用 (scanf/printf 可以)
// Linux 可改 getchar_unlocked/putchar_unlocked 更快
template<class T> bool read(T &x) { // EOF 回傳 false
  int c = getchar(); bool neg = false;
  while (c != '-' && (c < '0' || c > '9')) {
    if (c == EOF) return false;
    c = getchar();
  }
  if (c == '-') neg = true, c = getchar();
  for (x = 0; c >= '0' && c <= '9'; c = getchar())
    x = x * 10 + (neg ? -(c - '0') : c - '0');
  return true;
}
template<class T, class... R> // read(a, b, c)
bool read(T &x, R &...r) {
  return read(x) && read(r...);
}
template<class T> void write(T x, char end = '\n') {
  if (x < 0) putchar('-'); // 最小值也不會溢位
  char s[45]; int n = 0;
  do {
    int d = x % 10; x /= 10;
    s[n++] = '0' + (d < 0 ? -d : d);
  } while (x);
  while (n) putchar(s[--n]);
  if (end) putchar(end);
}
// 使用示範 (__int128_t 就是 __int128,
// cin/cout/printf 都不能直接讀寫它):
//   __int128_t a, b;
//   read(a, b);          // 一次讀好幾個
//   write(a * b);        // 結尾預設印換行
//   write(a, ' ');       // 結尾改印空白
//   while (read(a)) { }  // 一直讀到 EOF
