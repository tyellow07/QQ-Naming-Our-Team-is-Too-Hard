// 點在 arr[0..n-1], 對圓心的 x, y 巢狀三分搜
Pt arr[MXN];
int n = 10;
// 圓心 (x, y) 要蓋住所有點的半徑平方
double checky(double x, double y) {
    ld cmax = 0;
    for (int i = 0; i < n; i++) {  // 過程中回傳距離^2 避免不必要的根號運算
        cmax = max(cmax, (arr[i].x - x) * (arr[i].x - x) + (arr[i].y - y) * (arr[i].y - y));            
    }
    return cmax;
}
// 固定 x, 三分 y 找最小的半徑平方
double checkx(double x) {
    double yl = -1e9, yr = 1e9;
    while (yr - yl > EPS) {
        double ml = (yl + yl + yr) / 3, mr = (yl + yr + yr) / 3;
        if (checky(x, ml) < checky(x, mr))
            yr = mr;
        else
            yl = ml;
    }
    return checky(x, yl);
}
int main() {
    double xl = -1e9, xr = 1e9;
    while (xr - xl > EPS) {
        double ml = (xl + xl + xr) / 3, mr = (xl + xr + xr) / 3;
        if (checkx(ml) < checkx(mr))
            xr = mr;
        else
            xl = ml;
    }
    // 半徑 sqrt(checkx(xl)), 圓心 y 在 checkx 裡三分
}