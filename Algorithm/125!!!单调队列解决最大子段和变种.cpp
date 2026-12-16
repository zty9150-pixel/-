/*
题目：CSES - Maximum Subarray Sum II

题目描述：
给定长度为 n 的数组，求长度在 [a,b] 之间的连续子数组最大和。

思路：
1. 预处理前缀和 pre[i]。
2. 设子数组右端点为 i，左端点为 j+1，则：
   sum = pre[i] - pre[j]
3. 由长度限制得到：
   i-b <= j <= i-a
4. 问题转化为求区间 [i-b,i-a] 内前缀和的最小值。
5. 使用单调递增队列维护前缀和下标：
   - 删除队首过期下标（j < i-b）。
   - 队尾维护前缀和单调递增。
   - 加入新下标 i-a。
   - 用 pre[i] - pre[q.front()] 更新答案。

复杂度：
时间 O(n)，空间 O(n)。
*/
/*
题目：CSES - Maximum Subarray Sum II

题目描述：
给定长度为 n 的数组，求长度在 [a,b] 之间的连续子数组最大和。

思路：
1. 预处理前缀和 pre[i]。
2. 设子数组右端点为 i，左端点为 j+1，则：
 sum = pre[i] - pre[j]
3. 由长度限制得到：
 i-b <= j <= i-a
4. 问题转化为求区间 [i-b,i-a] 内前缀和的最小值。
5. 使用单调递增队列维护前缀和下标：
 - 删除队首过期下标（j < i-b）。
 - 队尾维护前缀和单调递增。
 - 加入新下标 i-a。
 - 用 pre[i] - pre[q.front()] 更新答案。

复杂度：
时间 O(n)，空间 O(n)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 2e5 + 10;

void solve()
{
  int n, a, b;
  cin >> n >> a >> b;

  vector<ll> v(n + 1);
  vector<ll> pre(n + 1);
  deque<ll> q;

  for (int i = 1; i <= n; ++i)
  {
    cin >> v[i];
    pre[i] = pre[i - 1] + v[i];
  }

  ll ans = LLONG_MIN;
  for (int i = a; i <= n; ++i)
  {
    if (!q.empty() && q.front() < i - b)
      q.pop_front();

    while (!q.empty() && pre[q.back()] > pre[i - a])
      q.pop_back();

    q.push_back(i - a);

    ans = max(ans, pre[i] - pre[q.front()]);
  }

  cout << ans;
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