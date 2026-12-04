void calcH(long long &t, long long &h, const long long p) {
	long long tmp=p-1; for(t=0;(tmp&1)==0;tmp/=2) t++; h=tmp;
}
// solve equation x^2 mod p = a
// !!!! (a != 0) !!!!!
bool solve(long long a, long long p, long long &x, long long &y) {
	if(p == 2) { x = y = 1; return true; }
	long long p2 = p / 2, tmp = mypow(a, p2, p);
	if (tmp == p - 1) return false;
	if ((p + 1) % 4 == 0) {
		x=mypow(a,(p+1)/4,p); y=p-x; return true;
	} else {
		long long t, h, b, pb; calcH(t, h, p);
		if (t >= 2) {
			do {b = rand() % (p - 2) + 2;
			} while (mypow(b, p / 2, p) != p - 1);
			pb = mypow(b, h, p);
		} long long s = mypow(a, h / 2, p);
		for (int step = 2; step <= t; step++) {
			long long ss = ((s * s) % p * a) % p;
			for(int i=0;i<t-step;i++) ss=mul(ss,ss,p);
			if (ss + 1 == p) s = (s * pb) % p;
      		pb = (pb * pb) % p;
		} x = (s * a) % p; y = p - x;
	} return true; 
}
