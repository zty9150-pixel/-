/*
题目：G - Coins（多重背包可达性优化）

【题目描述】
有 n 种硬币，第 i 种硬币面值为 A[i]，数量为 C[i]。
问使用这些硬币，能够凑出 1~m 中多少种不同的金额。

数据范围：
n <= 100, m <= 100000
A[i] <= 100000, C[i] <= 1000
多组测试，输入 0 0 结束。

【核心思路】
本题是多重背包的可达性 DP。

1. 原版多重背包：
   dp[j] = dp[j] || dp[j-k*A[i]]
   枚举当前硬币使用 k 枚，复杂度 O(n*m*C)。

2. 优化思路：
   不再每次从未使用当前硬币的状态出发枚举数量，
   而是借用已经使用过当前硬币的状态继续转移。

3. 状态定义：
   dp[j]：金额 j 是否能够凑出。
   cnt[j]：凑出金额 j 后，当前面值的硬币最多还剩多少枚。

4. 状态转移：
   (1) 如果 dp[j] 已经为 true：
       说明不使用当前硬币也能凑出 j，
       因此当前硬币全部保留。
       cnt[j] = C[i];

   (2) 如果 dp[j] 为 false，且 j >= A[i]，
       并且 cnt[j-A[i]] > 0：
       说明可以在凑出 j-A[i] 的基础上，
       再使用一枚当前硬币凑出 j。
       dp[j] = true;
       cnt[j] = cnt[j-A[i]] - 1;

   (3) 否则：
       cnt[j] = 0;

5. 为什么能优化？
   原版：每个金额都要枚举使用 0~C[i] 枚硬币。
   优化：利用前一个金额的状态，每次只增加一枚硬币，
         用 cnt 记录剩余数量，避免重复枚举。

6. 遍历方向：
   金额必须从小到大遍历。
   因为需要使用当前轮刚刚更新的 cnt[j-A[i]]。

【复杂度】
时间：O(n*m)
空间：O(m)

【适用范围】
主要适用于有限数量、固定增量的可达性 DP。
不是所有多重背包都能使用此优化。
*/

// 参考代码
#include <bits/stdc++.h>
using namespace std;

void solve()
{
  int n, m;
  while (cin >> n >> m && (n || m))
  {
    vector<int> a(n + 1), c(n + 1);

    for (int i = 1; i <= n; ++i)
      cin >> a[i];
    for (int i = 1; i <= n; ++i)
      cin >> c[i];

    vector<bool> dp(m + 1, false);
    vector<int> cnt(m + 1, 0);

    dp[0] = true;

    for (int i = 1; i <= n; ++i)
    {
      for (int j = 0; j <= m; ++j)
      {
        if (dp[j])
          cnt[j] = c[i];
        else if (j >= a[i] && cnt[j - a[i]] > 0)
        {
          dp[j] = true;
          cnt[j] = cnt[j - a[i]] - 1;
        }
        else
          cnt[j] = 0;
      }
    }

    int ans = 0;
    for (int j = 1; j <= m; ++j)
      ans += dp[j];

    cout << ans << '\n';
  }
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  solve();
  return 0;
}