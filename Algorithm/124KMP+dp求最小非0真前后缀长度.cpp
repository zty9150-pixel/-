/*
题目：串的前缀

【题目描述】
给定一个长度为 n 的小写字母字符串 s。

对于每个前缀 a，定义周期 Q：
1. Q 是 a 的 proper 前缀（Q != a）。
2. a 是 Q + Q 的前缀。
3. Q 可以为空串。

求所有前缀的最大周期长度之和。

【初始思路：枚举周期长度】

1. 对于长度为 i 的前缀，尽可能寻找最长的周期。
2. 从 i-1 开始枚举周期长度 p，逐渐减小。
3. 判断 p 是否满足周期条件。

周期判断：
    a[0...i-p-1] == a[p...i-1]

也就是：
    前缀长度 i-p == 后缀长度 i-p

等价于判断是否存在长度为 i-p 的 Border。

4. 从大到小枚举 p，第一个满足条件的就是最大周期。
5. 找到后累加答案，继续处理下一个前缀。

【复杂度】
每次判断可以通过字符串哈希做到 O(1)。
每个前缀最多枚举 O(i) 个周期。

总时间复杂度：O(n²)
空间复杂度：O(n)

【进一步优化方向】
利用 KMP 的 nex（前缀函数）：

1. nex[i] 表示当前前缀的最长 Border。
2. 所有 Border 都可以沿着 nex 失配链寻找。
3. 建立失配树：nex[i] -> i。
4. 利用树形 DP，求每个节点最短的正数 Border。
5. 最大周期 = 前缀长度 - 最短正数 Border。

最终可以优化到 O(n)。

注意：
不能简单认为连续几个前缀的最大周期相同。
例如 aabaab，长度为 6 的前缀最大周期为 3，
长度为 5 的前缀最大周期却为 4。
需要利用 KMP 失配树的父子关系进行批量更新。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
  int n;
  string s;
  cin >> n >> s;

  vector<int> nex(n), dp(n);

  ll ans = 0;

  for (int i = 1, j = 0; i < n; ++i)
  {
    while (j && s[i] != s[j])
      j = nex[j - 1];

    if (s[i] == s[j])
      ++j;

    nex[i] = j;
  }

  for (int i = 0; i < n; ++i)
  {
    if (nex[i])
    {
      int t = nex[i];
      dp[i] = (dp[t - 1] ? dp[t - 1] : t);
    }

    if (dp[i])
      ans += i + 1 - dp[i];
  }

  cout << ans << '\n';
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  solve();
  return 0;
}