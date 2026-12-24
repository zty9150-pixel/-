/*
题目：保卫王国大道（树上最小点覆盖）

题目描述：
给定一棵包含 n 个节点、n-1 条边的无向树。
选择部分节点建立军营，每个军营可以保护所有与其直接相连的边。
求覆盖所有边所需的最少军营数量。

思路：树形 DP（选与不选）

1. 状态定义：
   dp[u][0]：不选择 u，覆盖其子树内部所有边的最少军营数。
   dp[u][1]：选择 u，覆盖其子树内部所有边的最少军营数。

2. 初始化：
   dp[u][0] = 0;
   dp[u][1] = 1;

3. 状态转移：
   若当前节点不选，为覆盖父子之间的边，子节点必须选择。
       dp[u][0] += dp[v][1];

   若当前节点选择，父子之间的边已经被覆盖，
   子节点可以自由选择，取两种状态的最小值。
       dp[u][1] += min(dp[v][0], dp[v][1]);

4. 最终答案：
   ans = min(dp[1][0], dp[1][1]);

注意：
1. 无向树双向建边，DFS 时跳过父节点。
2. 任意选择根节点均不影响最终答案。
3. 使用后序遍历，先处理子节点，再更新父节点。

推广：
若每个节点建立军营的代价为 w[u]，
只需要将 dp[u][1] 初始化为 w[u]，其余转移不变。

复杂度：
时间 O(n)，空间 O(n)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 2e5 + 10;

int n;
vector<int> g[N];
int dp[N][2];

void dfs(int x, int fa)
{
  dp[x][0] = 0;
  dp[x][1] = 1;

  for (int i : g[x])
  {
    if (i == fa)
      continue;

    dfs(i, x);

    dp[x][0] += dp[i][1];
    dp[x][1] += min(dp[i][1], dp[i][0]);
  }
}

void solve()
{
  cin >> n;
  for (int i = 1; i <= n - 1; ++i)
  {
    int x, y;
    cin >> x >> y;

    g[x].push_back(y);
    g[y].push_back(x);
  }

  dfs(1, 0);

  cout << min(dp[1][1], dp[1][0]);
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
