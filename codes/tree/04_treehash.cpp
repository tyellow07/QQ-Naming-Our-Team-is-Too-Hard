map<vector<int>,int> id; //rooted
int dfs(int x,int f){
    vector<int> s;
    for(int u:E[x]){
        if(u == f) continue;
        s.push_back(dfs(u,x));
    }
    sort(s.begin(), s.end());
    if(!id.count(s)) id[s] = id.size();
    return id[s];
}

const long long mask = std::chrono::steady_clock::now().time_since_epoch().count();
//13 17 5
//13 17 7
long long shift(long long x) { // XOR shift (1-1 func)
  x ^= mask;
  x ^= x << 13;
  x ^= x >> 7;
  x ^= x << 17;
  x ^= mask;
  return x;
}

long long dfs(int x,int f){
    long long ret = 1; // 需要常數
     for(int u:E[x]){
        if(u == f) continue;
        ret += shift(dfs(u,x));
    }
    // ret ^= rand_mask //如果xor hash被卡
    return ret;
}