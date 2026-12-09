// 最小覆蓋圓: 點在 arr[0..n-1], 巢狀三分搜圓心 x, y
// x, y 各三分 100 次, O(100^2 n)
Pt arr[MXN];
int n = 10;
// 圓心 (x, y) 要蓋住所有點的半徑平方 (不開根號)
ld checky(ld x, ld y) {
  ld cmax = 0;
  for (int i = 0; i < n; i++)
    cmax = max(cmax, abs2(arr[i] - Pt(x, y)));
  return cmax;
}
// 固定 x, 三分 y 找最小的半徑平方
ld checkx(ld x) {
  ld yl = -1e9, yr = 1e9;
  for (int it = 0; it < 100; it++) {
    ld ml = (yl + yl + yr) / 3,
       mr = (yl + yr + yr) / 3;
    if (checky(x, ml) < checky(x, mr)) yr = mr;
    else yl = ml;
  }
  return checky(x, yl);
}
int main() {
  ld xl = -1e9, xr = 1e9;
  for (int it = 0; it < 100; it++) {
    ld ml = (xl + xl + xr) / 3,
       mr = (xl + xr + xr) / 3;
    if (checkx(ml) < checkx(mr)) xr = mr;
    else xl = ml;
  }
  // 半徑 sqrt(checkx(xl)), 圓心 y 在 checkx 裡三分
}