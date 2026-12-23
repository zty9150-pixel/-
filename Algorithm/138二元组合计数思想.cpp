/*
题目：区间划分问题

题目描述：
给定一个长度为 n 的 01 字符串，将其划分为若干个连续非空区间，
要求每个区间内 0 和 1 的数量相等。
求合法划分方案数，对 998244353 取模。

思路：权值转化 + 前缀和 + 组合计数

1. 将 0 转化为 -1，1 转化为 +1。
   问题转化为将数组划分为若干个区间和为 0 的子数组。

2. 从左向右维护前缀和 sum。
   每当 sum == 0 时，就找到一个最小合法单位。
   若最终 sum != 0，则不存在合法划分，输出 0。

3. 假设共有 cnt 个最小合法单位，则存在 cnt-1 个分割位置。
   由于任意相邻合法单位合并后仍然合法，
   每个分割位置均有两种独立选择：分割或合并。

4. 根据乘法原理：
       ans = 2^(cnt-1) % mod

   也可以利用组合数和二项式定理推导：
       ans = Σ C(cnt-1,i) = 2^(cnt-1)
       其中 0 <= i <= cnt-1。

正确性：
合法分割点的前缀和必然为 0，
且任意两个前缀和为 0 的位置之间的区间一定合法，
因此所有内部合法分割点均可自由选择，不重不漏。

实现优化：
初始 ans = 1，每遇到一个前缀和为 0 的非末尾位置，
直接执行 ans = ans * 2 % mod，无需快速幂。

推广：
若要求恰好划分为 k 个合法区间，
则从 cnt-1 个分割位置中选择 k-1 个：
    ans = C(cnt-1,k-1)

复杂度：
时间 O(n)，额外空间 O(1)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 10;
const ll p = 998244353;

ll qmi(ll a, int b)
{
   ll res = 1;
   while (b)
   {
      if (b & 1)
         res = res * a % p;
      a = a * a % p;
      b >>= 1;
   }
   return res;
}

void solve()
{
   string s;
   cin >> s;

   int cnt = 0;
   int sum = 0;
   for (auto c : s)
   {
      if (c == '0')
         sum--;
      else
         sum++;
      if (sum == 0)
         cnt++;
   }
   cout << qmi(2, cnt - 1);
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
