// void dfs(int u, int fa)
// {
//   for (int v : g[u])
//   {
//     if (v == fa)
//       continue;

//     dfs(v, u);

//     for (int j = W; j >= 1; --j)
//     {
//       for (int k = 1; k <= j; ++k)
//       {
//         dp[u][j] = max(dp[u][j],
//                        dp[u][j - k] + dp[v][k]);
//       }
//     }
//   }
// }

// dfs得到本节点使用i点力气后的最优选择，而遍历1-k就是选择分配多少力气给子树与自己已经合并的树，从而构成最优选择