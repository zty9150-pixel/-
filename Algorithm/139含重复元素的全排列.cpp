/*
题目：蓝桥杯 2025 省赛 C++ A组 - 黑客

题目描述：
一个 n*m 的矩阵，将行数 n、列数 m 和所有矩阵元素
共计 k=n*m+2 个正整数打乱顺序。
给定打乱后的序列，求可能的不同原矩阵数量，答案对 1e9+7 取模。

知识点：因数枚举 + 多重集排列 + 阶乘预处理 + 逆元


一、含重复元素的全排列公式（多重集排列）

给定 N 个元素，其中有 t 种不同的元素，
每种元素的出现次数分别为 c1,c2,...,ct。

不同排列的数量为：
    ans = N! / (c1! * c2! * ... * ct!)

原理：
先将所有元素视为不同元素，共有 N! 种排列。
由于相同元素之间交换位置不会产生新的排列，
因此需要除去每种相同元素内部的重复排列数量。

例如：
    1 1 2 2 3

不同排列数量为：
    5! / (2! * 2! * 1!) = 30

也可以通过组合数推导：
    C(N,c1) * C(N-c1,c2) * ... * C(ct,ct)
    = N! / (c1! * c2! * ... * ct!)


二、本题思路

1. 使用 map 统计所有数字的出现次数 mp[x]。
2. 预处理阶乘数组 fac。
3. 令 len = k-2，则矩阵满足 n*m = len。
4. 枚举 len 的所有因数对 (n,m)，只需枚举到 sqrt(len)。
5. 判断因数对是否合法：
   - n != m 时，两个数字均至少出现一次。
   - n == m 时，该数字至少出现两次。
6. 取走行数和列数后，对剩余元素使用多重集排列公式。
7. 累加所有合法矩阵规格的贡献。


三、公式优化

若每次枚举因数对都重新计算分母，会产生大量重复计算。
因此提前计算公共部分：

    sum = ∏ fac[mp[x]]
    inv = qmi(sum, mod-2)
    base = fac[len] * inv % mod

即：
    base = len! / (c1! * c2! * ... * ct!)

注意：此时分母使用的是尚未取走行数和列数的原始出现次数。

情况一：n != m

设 n 出现 x 次，m 出现 y 次。
取走后分别剩余 x-1、y-1 次。

由于：
    x! / (x-1)! = x
    y! / (y-1)! = y

因此只需要在 base 上乘以 x*y 修正分母。
同时 n*m 和 m*n 属于不同矩阵规格，需要乘 2。

    ans += base * mp[n] * mp[m] * 2

情况二：n == m

设 n 出现 x 次，取走两个后剩余 x-2 次。

由于：
    x! / (x-2)! = x*(x-1)

且交换行列数不会产生新的矩阵规格。

    ans += base * mp[n] * (mp[n]-1)


四、核心代码

    ll sum = 1;

    for (auto &[x, v] : mp)
        sum = sum * fac[v] % mod;

    ll base = fac[len] * qmi(sum, mod-2) % mod;

    for (int i = 1; 1LL*i*i <= len; ++i)
    {
        if (len % i != 0)
            continue;

        int n = i, m = len / i;

        if (n == m)
            ans = (ans + base * mp[n] % mod * (mp[n]-1)) % mod;
        else
            ans = (ans + base * mp[n] % mod * mp[m] % mod * 2) % mod;
    }

出现次数不足时，贡献自然为 0，可以省略合法性判断。


五、总结

1. 含重复元素的全排列：总阶乘除以各元素出现次数的阶乘之积。
2. 模意义下的除法使用逆元，可以将整个分母统一求逆。
3. 取走一个出现 c 次的元素，分母修正系数为 c。
4. 取走两个相同元素，分母修正系数为 c*(c-1)。
5. 推广：取走 t 个相同元素，修正系数为 c!/(c-t)!。
6. 注意行列交换、重复元素以及连续乘法取模。

复杂度：
时间 O(klogk + logmod)，空间 O(k)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll p = 1e9 + 7;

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
  int k;
  cin >> k;

  map<int, int> mp;
  vector<ll> fac(k + 1);

  fac[0] = 1;
  for (int i = 1; i <= k; ++i)
    fac[i] = fac[i - 1] * i % p;

  for (int i = 1; i <= k; ++i)
  {
    int x;
    cin >> x;
    mp[x]++;
  }

  ll sum = 1;

  for (auto &[x, v] : mp)
    sum = sum * fac[v] % p;

  ll inv = qmi(sum, p - 2);

  k -= 2;

  ll base = fac[k] * inv % p;
  ll ans = 0;

  for (int i = 1; 1LL * i * i <= k; ++i)
  {
    if (k % i != 0)
      continue;

    int n = i, m = k / i;

    if (n == m)
    {
      if (mp[n] < 2)
        continue;

      ans = (ans + base * mp[n] % p * (mp[n] - 1)) % p;
    }
    else
    {
      if (!mp[n] || !mp[m])
        continue;

      ans = (ans + base * mp[n] % p * mp[m] % p * 2) % p;
    }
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