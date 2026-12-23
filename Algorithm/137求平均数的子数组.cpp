/*
题目：序列求和

题目描述：
给定长度为 n 的正整数数组 a 和正整数 k，
求满足区间和 >= 区间长度 * k 的连续子数组数量。
即求平均值 >= k 的连续子数组数量。

思路：前缀和 + 离散化 + 权值树状数组

方法一：权值转化
将每个 a[i] 减去 k，原问题转化为求区间和 >= 0 的数量。
    pre[i] = pre[i-1] + a[i] - k

方法二：构造函数
    pre[r] - pre[l-1] >= (r-l+1)*k
    pre[r] - r*k >= pre[l-1] - (l-1)*k

令 f(i) = pre[i] - i*k，则：
    f(r) >= f(l-1)

两种转化方式完全等价。

具体做法：
1. 预处理转化后的前缀和 pre。
2. 问题转化为统计满足以下条件的二元组数量：
       0 <= i < j <= n
       pre[i] <= pre[j]
3. 由于减去 k 后可能出现负数，前缀和不再保证单调，
   因此对前缀和进行离散化，使用权值树状数组维护出现次数。
4. 从下标 0 开始遍历，设当前前缀和的离散化排名为 pos：
       ans += ask(pos);
       update(pos, 1);

注意：
1. pre[0] 也需要参与离散化和统计。
2. 先查询再插入，避免统计空区间。
3. 前缀和与答案使用 long long。

本质：
平均值问题 -> 区间和问题 -> 不等式二元组计数（逆序对变种）。

复杂度：
时间 O(nlogn)，空间 O(n)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
  int n, k;
  cin >> n >> k;

  vector<int> a(n + 1);
  vector<ll> pre(n + 1);
  vector<int> t(n + 2);

  auto add = [&](int x, int k)
  {
    for (int i = x; i <= n + 1; i += i & -i)
      t[i] += k;
  };

  auto ask = [&](int x)
  {
    ll res = 0;
    for (int i = x; i > 0; i -= i & -i)
      res += t[i];
    return res;
  };

  for (int i = 1; i <= n; ++i)
  {
    cin >> a[i];
    pre[i] = pre[i - 1] + (ll)a[i] - k;
  }

  vector<ll> b = pre;
  sort(b.begin(), b.end());
  b.erase(unique(b.begin(), b.end()), b.end());

  auto id = [&](ll x)
  {
    return lower_bound(b.begin(), b.end(), x) - b.begin() + 1;
  };

  ll ans = 0;
  add(id(pre[0]), 1);

  for (int i = 1; i <= n; ++i)
  {
    ans += ask(id(pre[i]));
    add(id(pre[i]), 1);
  }

  cout << ans;
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  solve();

  return 0;
}