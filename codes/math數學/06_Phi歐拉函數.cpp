// phi(n) = 1..n 中和 n 互質的個數, O(sqrt n)
long long phi(long long n) {
    long long res = n, a = n;
    for (long long i = 2; i * i <= a; i++) {
        if (a % i) continue;
        res = res / i * (i - 1);
        while (a % i == 0) a /= i;
    }
    if (a > 1) res = res / a * (a - 1);
    return res;
}
// 線性篩 O(n) 建表: ph[i] = phi(i), pri = 質數
// n <= MXN
vector<int> pri;
bool not_prime[MXN + 10];
int ph[MXN + 10];
void phiSieve(int n) {
    ph[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!not_prime[i])
            pri.push_back(i), ph[i] = i - 1;
        for (int p : pri) {
            if (i * p > n) break;
            not_prime[i * p] = true;
            if (i % p == 0) { // phi(ip) = phi(i) * p
                ph[i * p] = ph[i] * p;
                break;
            }
            ph[i * p] = ph[i] * (p - 1);
        }
    }
}
