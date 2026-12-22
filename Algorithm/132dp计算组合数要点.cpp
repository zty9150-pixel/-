/*
题目：组合数

题目描述：
给定三个整数 n、m、c，求 C(n,m) % c。
数据范围：1 <= n*m <= 1e7，0 <= m <= n，2 <= c <= 1e7。

由于 c 不一定是质数，不能直接使用费马小定理求逆元，
因此采用杨辉三角递推计算组合数。

一、普通二维 DP

状态定义：
    dp[i][j] 表示从前 i 个元素中选择 j 个元素的方案数。

状态转移：
    不选择第 i 个元素：dp[i-1][j]
    选择第 i 个元素：dp[i-1][j-1]

    dp[i][j] = (dp[i-1][j] + dp[i-1][j-1]) % c;

初始化：
    dp[i][0] = 1;
    其余状态初始化为 0。

枚举范围：
    1 <= i <= n
    1 <= j <= min(i,m)

最终答案：
    dp[n][m]

时间复杂度：O(nm)
空间复杂度：O(nm)


二、剪枝优化

1. 组合数对称性

    C(n,m) = C(n,n-m)

    m = min(m,n-m);

    优先计算选择数量较小的组合数。

2. 上界剪枝

    当前只有 i 个元素，最多选择 i 个；
    最终只需要选择 m 个，超过 m 的状态没有贡献。

    j <= min(i,m)

3. 下界剪枝

    当前已经选择 j 个元素，剩余 n-i 个元素。
    即使剩余元素全部选择，也必须能够达到目标 m。

    j + (n-i) >= m
    j >= m-n+i

    由于 dp[i][0] 已经单独初始化，
    因此状态转移的最终枚举范围为：

    max(1,m-n+i) <= j <= min(i,m)

4. 滚动数组优化

    当前行只依赖上一行，因此可以压缩为一维数组。
    类似于 01 背包，倒序枚举 j，防止重复选择当前元素。

    dp[j] = (dp[j] + dp[j-1]) % c;

5. 取模常数优化

    由于 dp[j] 和 dp[j-1] 均小于 c，
    两者相加一定小于 2*c，因此最多减去一次 c。

    dp[j] += dp[j-1];
    if (dp[j] >= c)
        dp[j] -= c;

优化后复杂度：
    令 k = min(m,n-m)
    时间 O(n + k*(n-k))
    空间 O(k+1)
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 10;

void solve()
{
  int n, m, c;
  cin >> n >> m >> c;

  m = min(m, n - m);

  vector<int> dp(m + 1);
  dp[0] = 1;

  for (int i = 1; i <= n; ++i)
  {
    for (int j = min(i, m); j >= max(1, m - n + i); --j)
    {
      dp[j] += dp[j - 1];

      if (dp[j] >= c)
        dp[j] -= c;
    }
  }

  cout << dp[m];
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
