/*
题目：道路与航路（Roads and Planes）

题目描述：
给定 T 个城镇、R 条公路、P 条航路及起点 S。
公路为双向边，边权非负。
航路为单向边，边权可能为负，且保证从终点无法返回起点。
求起点 S 到所有城镇的最短距离，不可达则输出 NO PATH。

思路：连通块缩点 + 拓扑排序 + 多源 Dijkstra

一、性质分析

1. 公路为双向非负权边，可能形成环，无法直接使用 DAG DP。
2. 航路可能存在负权边，无法直接使用 Dijkstra。
3. 由于航路的终点无法返回起点，因此任何环都不包含航路。
4. 将所有通过公路相互连通的节点划分为一个连通块，
   将每个连通块视为一个整体，则连通块之间一定构成 DAG。

因此：
    连通块内部：使用 Dijkstra 求最短路。
    连通块之间：使用拓扑排序 + DAG DP 进行状态转移。


二、预处理连通块

仅使用公路建图，通过 BFS、DFS 或并查集划分连通块。

维护：
    id[i]     表示节点 i 所属的连通块编号。
    block[i]  保存第 i 个连通块中的所有节点。
    deg[i]    表示第 i 个连通块的入度。
    dist[i]   表示起点 S 到节点 i 的最短距离。

读入航路 u -> v 时：
    air[u].push_back({v,w});
    deg[id[v]]++;


三、拓扑排序

初始化：
    dist[S] = 0，其余为 INF。
    将所有入度为 0 的连通块加入队列。

每次取出一个入度为 0 的连通块，
说明所有来自其他连通块的状态转移均已完成。


四、连通块内部运行多源 Dijkstra

由于一个连通块可能存在多个航路入口，
需要将块内所有 dist[u] != INF 的节点加入小根堆。

仅通过公路进行松弛：
    dist[v] = min(dist[v], dist[u] + w);

即使部分节点的初始距离为负数，
由于块内所有边权非负，仍然可以使用 Dijkstra。


五、连通块之间进行 DAG DP

当前连通块内部最短路计算完成后，
遍历块内所有节点的出发航路 u -> v。

若 dist[u] != INF，则进行状态转移：
    dist[v] = min(dist[v], dist[u] + w);

同时减少目标连通块的入度：
    if (--deg[id[v]] == 0)
        q.push(id[v]);

重复上述过程，直到拓扑队列为空。


注意：
1. 拓扑排序维护的是连通块的入度，而不是单个节点的入度。
2. 所有入度为 0 的连通块都需要入队，包括不可达连通块。
3. 不可达节点不能参与负权边松弛，否则 INF + w 可能小于 INF。
4. 即使航路起点不可达，也必须减少目标连通块的入度。
5. 必须先完成块内 Dijkstra，再统一处理块间航路转移。
6. 缩点仅用于确定处理顺序，仍需保留每个节点各自的最短距离。

复杂度：
    时间 O((T+R)log(T+R) + P)
    空间 O(T+R+P)

核心思想：
    Dijkstra 利用边权非负保证最短距离能够确定。
    DAG DP 利用拓扑顺序保证所有前驱状态已经确定。
    将复杂图按照不同性质拆分，分别使用对应的算法解决。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using PII = pair<int, int>;
using PLI = pair<ll, int>;

const ll INF = 1LL << 60;

void solve()
{
  int n, r, p, s;
  cin >> n >> r >> p >> s;

  vector<vector<PII>> road(n + 1), air(n + 1);
  vector<vector<int>> block(n + 1);
  vector<int> id(n + 1), deg(n + 1);
  vector<ll> dist(n + 1, INF);

  for (int i = 1; i <= r; ++i)
  {
    int u, v, w;
    cin >> u >> v >> w;

    road[u].push_back({v, w});
    road[v].push_back({u, w});
  }

  int cnt = 0;

  for (int i = 1; i <= n; ++i)
  {
    if (id[i])
      continue;

    queue<int> q;
    q.push(i);
    id[i] = ++cnt;

    while (!q.empty())
    {
      int u = q.front();
      q.pop();

      block[cnt].push_back(u);

      for (auto [v, w] : road[u])
      {
        if (id[v])
          continue;

        id[v] = cnt;
        q.push(v);
      }
    }
  }

  for (int i = 1; i <= p; ++i)
  {
    int u, v, w;
    cin >> u >> v >> w;

    air[u].push_back({v, w});
    deg[id[v]]++;
  }

  queue<int> q;

  for (int i = 1; i <= cnt; ++i)
  {
    if (deg[i] == 0)
      q.push(i);
  }

  dist[s] = 0;

  while (!q.empty())
  {
    int k = q.front();
    q.pop();

    priority_queue<PLI, vector<PLI>, greater<PLI>> pq;

    for (int u : block[k])
    {
      if (dist[u] != INF)
        pq.push({dist[u], u});
    }

    while (!pq.empty())
    {
      auto [d, u] = pq.top();
      pq.pop();

      if (d != dist[u])
        continue;

      for (auto [v, w] : road[u])
      {
        if (dist[v] > d + w)
        {
          dist[v] = d + w;
          pq.push({dist[v], v});
        }
      }
    }

    for (int u : block[k])
    {
      for (auto [v, w] : air[u])
      {
        if (dist[u] != INF)
          dist[v] = min(dist[v], dist[u] + w);

        if (--deg[id[v]] == 0)
          q.push(id[v]);
      }
    }
  }

  for (int i = 1; i <= n; ++i)
  {
    if (dist[i] == INF)
      cout << "NO PATH\n";
    else
      cout << dist[i] << '\n';
  }
}

int main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  solve();

  return 0;
}