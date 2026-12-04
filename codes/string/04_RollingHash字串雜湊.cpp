// 雙模數 hash, getHash(l, r) = s[l..r] 的 hash
// base 要比字元的值大, 不然會有必然的碰撞
struct RollingHash {
  static const int psz = 2;
  vector<long long> primes = {131, 75577};
  vector<long long> MOD = {998244353, 1000000007};
  vector<array<long long, psz>> hash, base;
  void init(const string &s) { // s 不能是空的
    int n = s.size();
    hash.assign(n, {}); base.assign(n, {});
    for (int i = 0; i < psz; i++) {
      hash[0][i] = s[0];
      base[0][i] = 1;
    }
    for (int i = 1; i < n; i++) {
      for (int j = 0; j < psz; j++) {
        long long b = primes[j], M = MOD[j];
        hash[i][j] = (hash[i - 1][j] * b + s[i]) % M;
        base[i][j] = base[i - 1][j] * b % M;
      }
    }
  }
  array<long long, psz> getHash(int l, int r) {
    if (l == 0) return hash[r];
    array<long long, psz> ret = hash[r];
    for (int i = 0; i < psz; i++) {
      ret[i] -= hash[l - 1][i] * base[r - l + 1][i]
                % MOD[i];
      if (ret[i] < 0) ret[i] += MOD[i];
    }
    return ret;
  }
} Hash;
