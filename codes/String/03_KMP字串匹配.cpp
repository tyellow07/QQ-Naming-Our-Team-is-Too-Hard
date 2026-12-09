// pi[i] = 最大的 k 使得 s[0...(k-1)] = s[i-(k-1)...i]
vector<int> prefunc(const string& s) {
  int n = s.size();
  vector<int> pi(n);
  for (int i = 1, j = 0; i < n; ++i) {
    j = pi[i - 1];
    // 取次小LCP
    while (j && s[j] != s[i]) j = pi[j - 1];
    if (s[j] == s[i]) ++j;
    pi[i] = j;
  }
  return pi;
}
// 找 s 在 str 中出現的所有位置, O(|str| + |s|)
vector<int> kmp(string str, string s) {
  vector<int> nxt = prefunc(s);
  vector<int> ans;
  for (int i = 0, j = 0; i < (int)str.size(); i++) {
    while (j && str[i] != s[j]) j = nxt[j - 1];
    if (str[i] == s[j]) j++;
    if (j == (int)s.size()) {
      ans.push_back(i - (int)s.size() + 1);
      j = nxt[j - 1];
    }
  }
  return ans;
}
