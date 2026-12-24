/*
题目：左孩子右孩子（多叉树转二叉树）

题目描述：
给定一棵以 1 为根的多叉树，通过左孩子右兄弟表示法
将其转换为二叉树，允许任意调整兄弟节点的排列顺序。
求转换后二叉树的最大高度，单个节点的高度为 0。

转换规则：
1. 左指针指向当前节点的第一个孩子。
2. 右指针指向当前节点的下一个兄弟。

思路：树形 DP + 贪心

1. 状态定义：
   dp[u]：以 u 为根的多叉子树转换为二叉树后的最大高度。

2. 初始化：
   叶子节点没有孩子，因此 dp[u] = 0。

3. 状态转移：
   假设当前节点有 cnt 个孩子。
   转换后所有孩子可以通过右兄弟指针连接成一条链。

   为了使高度最大，应将转换后子树高度最大的孩子
   放在兄弟链的最后，使最长路径经过全部 cnt 个孩子，
   再继续向其子树内部延伸。

   dp[u] = cnt + max(dp[v]);

4. 具体实现：
   int cnt = 0, mx = 0;

   for (int v : g[u])
   {
       cnt++;
       dfs(v);
       mx = max(mx, dp[v]);
   }

   dp[u] = cnt + mx;

5. 最终答案：
   ans = dp[1];

注意：
1. 输入已经给出父子关系，单向建边即可。
2. 不需要真正构建二叉树，也不需要对子节点排序。
3. 树的高度按照路径经过的边数计算。

复杂度：
时间 O(n)，空间 O(n)。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 2e5 + 10;

int n;
vector<int> g[N];
int dp[N];

void dfs(int x)
{
  int cnt = 0;
  int mx = 0;
  for (int i : g[x])
  {
    cnt++;
    dfs(i);
    mx = max(mx, dp[i]);
  }

  dp[x] = mx + cnt;
}

void solve()
{
  cin >> n;
  for (int i = 2; i <= n; ++i)
  {
    int x;
    cin >> x;

    g[x].push_back(i);
  }

  dfs(1);

  cout << dp[1];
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
