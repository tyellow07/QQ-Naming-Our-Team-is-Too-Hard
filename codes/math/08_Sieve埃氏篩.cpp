// notPrime[x] = 1 代表 x 不是質數
const int MXN = 1e8 + 50;
const int SQRTMXN = 1e4 + 50;
bitset<MXN> notPrime;
void sieve() {
    notPrime[0] = notPrime[1] = 1;
    for (int i = 2; i <= SQRTMXN; i++) {
        if (notPrime[i]) continue;
        for (long long j = i * i; j < MXN; j += i)
            notPrime[j] = 1;
    }
}
