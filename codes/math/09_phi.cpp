long long phi(long long n){   // 計算小於n的數中與n互質的有幾個
    long long res = n, a=n;    // O(sqrtN)
    for(long long i=2;i*i<=a;i++){
        if(a%i==0){
            res = res/i*(i-1);
            while(a%i==0) a/=i;
    }   }
    if(a>1) res = res/a*(a-1);
    return res;
}
