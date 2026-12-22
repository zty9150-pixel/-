#include <bits/stdc++.h>
using namespace std;
using ll = long long;

//**********************************拓扑排序模板 */
void solve()
{
  int n, m;
  cin >> n >> m;

  vector<vector<int>> g(n + 1);
  vector<int> deg(n + 1);
  vector<int> ans;
  queue<int> q;

  for (int i = 1; i <= m; ++i)
  {
    int u, v;
    cin >> u >> v;

    g[u].push_back(v);
    deg[v]++;
  }

  for (int i = 1; i <= n; ++i)
  {
    if (deg[i] == 0)
      q.push(i);
  }

  while (!q.empty())
  {
    int u = q.front();
    q.pop();

    ans.push_back(u);

    for (int v : g[u])
    {
      if (--deg[v] == 0)
        q.push(v);
    }
  }

  if (ans.size() != n)
  {
    cout << -1;
    return;
  }

  for (int x : ans)
    cout << x << ' ';
}

//**************************************DAG_DP */
void solve()
{
  int n, m;
  cin >> n >> m;

  vector<vector<int>> g(n + 1);
  vector<int> deg(n + 1);
  vector<int> dp(n + 1);
  queue<int> q;

  for (int i = 1; i <= m; ++i)
  {
    int u, v;
    cin >> u >> v;

    g[u].push_back(v);
    deg[v]++;
  }

  for (int i = 1; i <= n; ++i)
  {
    if (deg[i] == 0)
      q.push(i);
  }

  int cnt = 0;

  while (!q.empty())
  {
    int u = q.front();
    q.pop();

    cnt++;

    for (int v : g[u])
    {
      dp[v] = max(dp[v], dp[u] + 1);

      if (--deg[v] == 0)
        q.push(v);
    }
  }

  if (cnt != n)
  {
    cout << -1;
    return;
  }

  cout << *max_element(dp.begin() + 1, dp.end());
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  solve();

  return 0;
}