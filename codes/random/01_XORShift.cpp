const long long mask = std::chrono::steady_clock::now().time_since_epoch().count();
//13 17 5
//13 17 7
long long shift(long long x) { // XOR shift (1-1 func)
  x ^= x << 13;
  x ^= x >> 7;
  x ^= x << 17;
  x ^= mask;
  return x;
}