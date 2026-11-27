// WQS Binary Search Optimization
// Transition : dp[i] = min({dp[j-1].first + cost(j, i) - C,
//                           dp[j-1].second + 1})
// sim returns dp[n]
// finds minimum cost for x partition
int left = min_diff, right = max_diff, bestSim, bestCost, ret;
while(left <= right){
  int m = (l + r) / 2;
  auto res = sim(m);
  if(res.first <= k + eps){
      bestSim = m
      l = m + 1;
      bestCost = res.first;
      ret = res.second;
  }else r = m - 1;
}
// ans is bestCost + bestSim * ret
// maxPartition is ret