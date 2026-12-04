const long long inf = numeric_limits<long long>::max()/2;
struct Line {
    // y = ax + b
    long long a{0}, b{-inf};
    long long operator()(long long x) {
        return a * x + b;
    }
};

struct Seg{
    int l, r;
    Seg *ls{},*rs{};
    Line f{};
    Seg(int _l, int _r) : l(_l), r(_r) {}
    void add(Line g){
        int m = l + (r - l) / 2; // 負數也要往下取整
        if (g(m) > f(m)) swap(g, f);
        if(g.b == -inf || r - l == 1) return;
        if(g.a < f.a){
            if(!ls) ls = new Seg(l,m);
            ls->add(g);
        }else{
            if(!rs) rs = new Seg(m,r);
            rs->add(g);
        }
    }
    long long qry(long long x){
        int m = l + (r - l) / 2;
        long long y = f(x);
        if(x <  m && ls) y = max({y,ls->qry(x)});
        if(x >= m && rs) y = max({y,rs->qry(x)});
        return y;
    }
};
auto add = [&](Line g,int ql,int qr){ //新增線段 [ql,qr)
    auto find = [&](auto &&self,Seg * now,int l,int r) -> void {
        if(ql <= l && r <= qr){
            now->add(g);
            return;
        }
        int m = l + (r - l) / 2;
        if(ql < m) {
            if(!now->ls) now->ls = new Seg(l,m);
            self(self,now->ls,l,m);
        }
        if(qr > m){
            if(!now->rs) now->rs = new Seg(m,r);
            self(self,now->rs,m,r);
        }
    };
    find(find,st,-ninf,ninf);
};
//Seg *st = new Seg(-ninf,ninf); // [l,r)