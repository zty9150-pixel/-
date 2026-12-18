/*
题目：机甲战队

题目描述：
给定 n 个不同的机器人，至少选择一个机器人组成战队，
要求选择的机器人数量不能为 a 或 b。
求不同的战队组合数量，答案对 1e9+7 取模。

思路：组合计数 + 正难则反 + 快速幂 + 费马小定理

每个机器人都有选择和不选择两种情况，共有 2^n 种方案。
减去不选择任何机器人、恰好选择 a 个和恰好选择 b 个的情况。

答案（假设 1 <= a < b <= n）：
    ans = 2^n - 1 - C(n,a) - C(n,b)

组合数公式：
    C(n,m) = n! / (m! * (n-m)!)

由于取模运算不支持直接除法，需要将除法转化为乘以逆元。
根据费马小定理，当 p 为质数且 x % p != 0 时：
    x^(p-1) ≡ 1 (mod p)
    inv(x) = x^(p-2) % p


做法一：预处理阶乘 + 模逆元（适用于 n 较小）

预处理：
    fac[0] = 1;
    fac[i] = fac[i-1] * i % mod;

计算组合数：
    C(n,m) = fac[n] * inv(fac[m] * fac[n-m] % mod) % mod;

进一步优化：预处理逆阶乘
    ifac[i] = inv(i!)
    ifac[n] = qmi(fac[n], mod-2);
    ifac[i-1] = ifac[i] * i % mod;

则：
    C(n,m) = fac[n] * ifac[m] % mod * ifac[n-m] % mod;

时间复杂度：
    普通阶乘：预处理 O(n)，单次查询 O(log mod)。
    逆阶乘：预处理 O(n + log mod)，单次查询 O(1)。
空间复杂度：O(n)。

适用条件：n < mod，且能够预处理到 n。


做法二：阶乘约分 + 模逆元（适用于大 n 小 m）

当 n 达到 1e9 级别时，无法预处理所有阶乘。
利用组合数公式提前约去 (n-m)!：

    C(n,m) = n! / (m! * (n-m)!)
           = n*(n-1)*...*(n-m+1) / m!

利用组合数对称性：
    C(n,m) = C(n,n-m)
    m = min(m,n-m);

分别计算分子与分母：
    A = n*(n-1)*...*(n-m+1) % mod
    B = 1*2*...*m % mod

最后对整个分母求一次逆元：
    C(n,m) = A * qmi(B,mod-2) % mod;

避免对分母中的每个元素分别求逆元，
将单次查询复杂度从 O(m log mod) 优化至 O(m + log mod)。

时间复杂度：O(m + log mod)，其中 m 已取较小值。
空间复杂度：O(1)。

适用条件：约分后的 m 较小且 m < mod，允许 n >= mod。


注意：
1. 快速幂用于计算 2^n 和模逆元。
2. 取模减法需要加上 mod 防止负数。
3. 乘法过程中使用 long long 防止溢出。
4. 若 a == b，只能减去一次对应的组合数。
*/

// 快速幂与模逆元

#include <bits/stdc++.h>
using ll = long long;
const ll mod = 1e9 + 7;

ll qmi(ll a, ll b)
{
  ll res = 1;

  while (b)
  {
    if (b & 1)
      res = res * a % mod;

    a = a * a % mod;
    b >>= 1;
  }

  return res;
}

ll inv(ll x)
{
  return qmi(x, mod - 2);
}

// 普通阶乘预处理
const int N = 2e5 + 10;
ll fac[N];

void init()
{
  fac[0] = 1;

  for (int i = 1; i < N; ++i)
    fac[i] = fac[i - 1] * i % mod;
}

ll C(int n, int m)
{
  if (m < 0 || m > n)
    return 0;

  return fac[n] * inv(fac[m] * fac[n - m] % mod) % mod;
}

// 阶乘+逆阶乘预处理
const int N = 2e5 + 10;
ll fac[N], ifac[N];

void init()
{
  fac[0] = 1;

  for (int i = 1; i < N; ++i)
    fac[i] = fac[i - 1] * i % mod;

  ifac[N - 1] = inv(fac[N - 1]);

  for (int i = N - 1; i >= 1; --i)
    ifac[i - 1] = ifac[i] * i % mod;
}

ll C(int n, int m)
{
  if (m < 0 || m > n)
    return 0;

  return fac[n] * ifac[m] % mod * ifac[n - m] % mod;
}

// 大n小m的特殊情况处理
// ll C(ll n, ll m)
// {
//   if (m < 0 || m > n)
//     return 0;

//   m = min(m, n - m);

//   ll a = 1, b = 1;

//   for (ll i = 1; i <= m; ++i)
//   {
//     a = a * ((n - i + 1) % mod) % mod;
//     b = b * i % mod;
//   }

//   return a * inv(b) % mod;
// }
