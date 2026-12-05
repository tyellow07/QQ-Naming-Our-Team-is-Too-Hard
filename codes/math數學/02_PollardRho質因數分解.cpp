// n 要是合數, 回傳 n 的一個非平凡因數, O(n^(1/4))
// 需要 MillerRabin 的 mul
long long f(long long x, long long c, long long mod) {
    return (mul(x, x, mod) + c) % mod;
}
long long pollard_rho(long long n) {
    long long c = 1, x = 0, y = 0, p = 2, q, t = 0;
    while (t++ % 128 or gcd(p, n) == 1) {
        if (x == y) c++, y = f(x = 2, c, n);
        if ((q = mul(p, abs(x - y), n))) p = q;
        x = f(x, c, n); y = f(f(y, c, n), c, n);
    }
    return gcd(p, n);
}
// 質因數分解 (沒排序, 有重複), 要 miller_rabin
void factor(long long n, vector<long long> &res) {
    if (n == 1) return;
    if (miller_rabin(n)) { res.push_back(n); return; }
    long long d = pollard_rho(n);
    factor(d, res), factor(n / d, res);
}
