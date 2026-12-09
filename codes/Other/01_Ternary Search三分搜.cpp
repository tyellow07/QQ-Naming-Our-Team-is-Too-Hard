int l = 1, r = 100; // 結束時 l 是極小值的位置
while (l < r) {
  int lmid = l + (r - l) / 3; // l + 1/3區間大小
  int rmid = r - (r - l) / 3;  // r - 1/3區間大小
  long long lans = cal(lmid), rans = cal(rmid);
  // 求凹函數的極小值
  if (lans <= rans) r = rmid - 1;
  else l = lmid + 1;
}