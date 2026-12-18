/*
题目：AtCoder ABC120 D - Decayed Bridges

题目描述：
给定 n 个岛屿和 m 座双向桥，初始状态下所有岛屿两两可达。
按照输入顺序依次删除桥，求每次删除后无法互相到达的岛屿对数。

思路：离线逆序处理 + 并查集 + 增量维护

1. 并查集难以处理删边操作，因此逆序遍历，将删边转化为加边。

2. 初始状态下所有桥均已删除，每个岛屿都是独立的连通块。
   不连通点对数量为：
       sum = n * (n-1) / 2

3. 使用 siz[i] 维护以 i 为根的连通块大小。

4. 从第 m 条边开始逆序加边，每次先记录 ans[i] = sum。
   - 若两个端点已经连通，则跳过。
   - 否则合并两个连通块，并更新不连通点对数量：
       sum -= 1LL * siz[a] * siz[b];
       pre[a] = b;
       siz[b] += siz[a];

5. 最后正序输出 ans[1] 到 ans[m]。

贡献计算原理：
合并两个大小分别为 x、y 的连通块，
新增的连通点对数量为：
    C(x+y,2) - C(x,2) - C(y,2) = x*y

因此只需要维护每次合并产生的增量，无需重新遍历所有连通块。

注意：
1. 先记录答案，再合并，因为逆序加边前对应正序删边后的状态。
2. 即使两个端点已经连通，也需要记录当前答案。
3. 答案及乘法运算使用 long long，防止溢出。
4. 结合路径压缩与按大小合并优化并查集。

复杂度：
时间 O(n + mα(n))，空间 O(n+m)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 10;

void solve()
{
  int n, m;
  cin >> n >> m;

  vector<pair<int, int>> v(m + 1);
  vector<int> pre(n + 1);
  vector<int> siz(n + 1, 1);
  vector<int> ans(m + 1);

  iota(pre.begin(), pre.end(), 0);

  auto root = [&](int x) -> int
  {
    while (pre[x] != x)
    {
      pre[x] = pre[pre[x]];
      x = pre[x];
    }
    return x;
  };

  ll cnt = 0;
  ll sum = 1LL * n * (n - 1) / 2;

  for (int i = 1; i <= m; ++i)
    cin >> v[i].first >> v[i].second;

  for (int i = m; i >= 1; --i)
  {
    int a = v[i].first, b = v[i].second;
    a = root(a);
    b = root(b);

    ans[i] = sum;

    if (a == b)
    {
      continue;
    }
    else
    {
      pre[a] = b;
      sum -= siz[b] * siz[a];
      siz[b] += siz[a];
    }
  }
  for (int i = 1; i <= m; ++i)
    cout << ans[i] << '\n';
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
