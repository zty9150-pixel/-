/*
题目：CF 106C - Buns

【题目描述】
有 n 克面团，m 种馅料。

第 i 种馅料有 a[i] 克，每个带馅包子需要：
- b[i] 克馅料
- c[i] 克面团
- 售价 d[i]

因此第 i 种带馅包子最多制作 a[i] / b[i] 个。

另外可以制作不带馅的包子，每个需要：
- c0 克面团
- 售价 d0
- 数量不限

求最多能够获得多少收益。

【核心思路】
混合背包：多重背包 + 完全背包。

1. 定义 dp[j]：
   使用不超过 j 克面团能够获得的最大收益。

2. 带馅包子：多重背包
   每种带馅包子最多制作 a[i] / b[i] 个。
   使用二进制拆分，将其转换为若干组 0-1 物品。

   每组 num 个包子：
   消耗：num * c[i]
   收益：num * d[i]

   倒序遍历容量，进行 0-1 背包转移：
   dp[j] = max(dp[j], dp[j-cc] + dd);

3. 不带馅包子：完全背包
   不带馅包子数量不限，因此正序遍历容量：

   for (int j = c0; j <= n; ++j)
       dp[j] = max(dp[j], dp[j-c0] + d0);

4. 最终答案：
   dp[n]

   因为 dp[j] 表示使用不超过 j 克面团的最大收益，
   所以可以直接输出 dp[n]。

【复杂度】
设 K[i] = a[i] / b[i]。

时间复杂度：
O(n * Σlog(K[i]) + n)

空间复杂度：
O(n)

【知识点】
1. 多重背包二进制拆分。
2. 完全背包。
3. 混合背包。
4. 不超过容量的 DP 状态定义。

【易错点】
1. 带馅包子使用倒序遍历。
2. 不带馅包子使用正序遍历。
3. dp 全部初始化为 0，表示不超过当前容量。
4. 注意带馅包子的数量由馅料限制决定，而不是面团限制。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 10;

void solve()
{
  int n, m, c0, d0;
  cin >> n >> m >> c0 >> d0;

  vector<int> dp(n + 1, 0);

  for (int i = 1; i <= m; ++i)
  {
    int a, b, c, d;
    cin >> a >> b >> c >> d;

    int cnt = a / b;
    for (int k = 1; cnt > 0; k <<= 1)
    {
      int num = min(k, cnt);
      cnt -= num;

      int cc = num * c;
      int dd = num * d;

      for (int j = n; j >= cc; --j)
      {
        dp[j] = max(dp[j], dp[j - cc] + dd);
      }
    }
  }

  int ans = 0;
  for (int i = c0; i <= n; ++i)
  {
    dp[i] = max(dp[i], dp[i - c0] + d0);
  }
  cout << dp[n];
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  // int t;
  // cin >> t;
  // while (t--)
  {
    solve();
  }

  return 0;
}
