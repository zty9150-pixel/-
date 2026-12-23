/*
题目：压制二元组的总价值

题目描述：
给定两个长度为 n 的排列 A 和 B。
定义 pos[x] 表示数字 x 在排列 B 中的下标。
若二元组 (i,j) 满足：
    1. i < j
    2. pos[A[i]] < pos[A[j]]
则称其为压制二元组，其价值为 j-i。
求所有压制二元组的价值之和。

思路：下标映射 + 权值树状数组 + 贡献拆分

1. 预处理排列 B 中每个数字的位置：
       pos[B[i]] = i;

2. 构造新数组 C[i] = pos[A[i]]。
   问题转化为统计满足 i < j 且 C[i] < C[j] 的
   所有二元组的价值之和（逆序对变种）。

3. 固定右端点 j，假设存在 cnt 个合法左端点，
   所有合法左端点的下标之和为 sum。

   贡献拆分：
       Σ(j-i) = j*cnt - Σi
              = j*cnt - sum

4. 使用两棵权值树状数组，均以 C[i] 作为索引：
       tr1：维护已遍历元素的出现次数。
       tr2：维护已遍历元素在 A 中的下标之和。

5. 从左向右枚举右端点 j：
       int x = pos[A[j]];

       ll cnt = ask(tr1, x-1);
       ll sum = ask(tr2, x-1);

       ans += j*cnt - sum;

       update(tr1, x, 1);
       update(tr2, x, j);

注意：
1. 树状数组索引为元素在 B 中的位置，
   而第二棵树状数组维护的是元素在 A 中的位置之和。
2. 由于 A、B 均为排列，值域天然为 [1,n]，无需离散化。
3. 查询边界已知，直接查询前缀和即可，无需倍增。
4. 下标和与答案使用 long long。

核心推广：
普通逆序对只需要维护合法元素数量。
若要求二元组的价值之和，可以先拆分贡献公式，
再使用多棵树状数组分别维护所需信息。

复杂度：
时间 O(nlogn)，空间 O(n)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 2e5 + 10;

int n;
ll tr1[N], tr2[N];

int lowbit(int x)
{
  return x & -x;
}

void update(ll tr[], int x, ll k)
{
  for (int i = x; i <= n; i += lowbit(i))
    tr[i] += k;
}

ll ask(ll tr[], int x)
{
  ll sum = 0;

  for (int i = x; i > 0; i -= lowbit(i))
    sum += tr[i];

  return sum;
}

void solve()
{
  cin >> n;

  vector<int> a(n + 1);
  vector<int> pos(n + 1);

  for (int i = 1; i <= n; ++i)
    cin >> a[i];

  for (int i = 1; i <= n; ++i)
  {
    int x;
    cin >> x;
    pos[x] = i;
  }

  ll ans = 0;

  for (int i = 1; i <= n; ++i)
  {
    int x = pos[a[i]];

    ll cnt = ask(tr1, x - 1);
    ll sum = ask(tr2, x - 1);

    ans += i * cnt - sum;

    update(tr1, x, 1);
    update(tr2, x, i);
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