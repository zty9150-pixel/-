#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10;

int dp[N];

void solve()
{
  int n, m;
  cin >> n >> m;

  for (int i = 1; i <= n; ++i)
  {
    int w, v, s;
    cin >> w >> v >> s;

    for (int k = 1; s > 0; k <<= 1)
    {
      int num = min(k, s);
      s -= num;

      int ww = num * w;
      int vv = num * v;

      for (int j = m; j >= ww; --j)
        dp[j] = max(dp[j], dp[j - ww] + vv);
    }
  }

  cout << dp[m] << '\n';
}