/*
题目：AtCoder ABC221 D - Online games

题目描述：
有 N 个玩家，第 i 个玩家从第 Ai 天开始，连续登录 Bi 天。
求恰好有 k 个玩家登录的天数，k = 1,2,...,N。

思路：差分 + 扫描线
1. 将每个玩家的登录区间 [Ai, Ai+Bi-1] 转化为两个事件：
   - Ai：登录人数 +1。
   - Ai+Bi：登录人数 -1。
2. 将所有事件按照发生日期排序。
3. 维护当前登录人数 cnt，以及上一个事件日期 old。
4. 对于当前事件日期 k：
   - 上一个事件日期到当前日期之间，共 k-old 天。
   - 这段时间登录人数始终为 cnt。
   - ans[cnt] += k-old。
5. 处理当前日期的所有事件，更新 cnt。

注意：
同一天的事件需要全部处理，但可以不规定事件之间的先后顺序，
因为同一天事件之间的时间差为 0。

复杂度：
时间 O(NlogN)，空间 O(N)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 1e5 + 10;

void solve()
{
  int n;
  cin >> n;

  vector<pair<int, int>> v;
  vector<ll> ans(n + 1);

  for (int i = 1; i <= n; ++i)
  {
    int a, b;
    cin >> a >> b;

    v.push_back({a, 1});
    v.push_back({a + b, 0});
  }

  sort(v.begin(), v.end(), [](auto &a, auto &b)
       { return a.first < b.first; });

  auto [j, tag] = v.front();
  int cnt = 1;
  int old = j;
  ans[0] += j - 1;
  for (int i = 1; i < v.size(); ++i)
  {
    int k = v[i].first;
    int tag = v[i].second;

    ans[cnt] += k - old;
    old = k;

    if (tag)
      cnt++;
    else
      cnt--;
  }

  for (int i = 1; i <= n; ++i)
  {
    cout << ans[i] << ' ';
  }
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
