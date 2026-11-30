#include <bits/stdc++.h>
using namespace std;

const int N = 1010;

int dp[N][N];
string a, b;
string path;
set<string> ans;

void dfs(int i, int j)
{
    if (dp[i][j] == 0)
    {
        string s = path;
        reverse(s.begin(), s.end());
        ans.insert(s);
        return;
    }

    if (a[i] == b[j] &&
        dp[i][j] == dp[i - 1][j - 1] + 1)
    {
        path.push_back(a[i]);
        dfs(i - 1, j - 1);
        path.pop_back();
    }

    if (dp[i][j] == dp[i - 1][j])
        dfs(i - 1, j);

    if (dp[i][j] == dp[i][j - 1])
        dfs(i, j - 1);
}

void solve()
{
    cin >> a >> b;

    int n = a.size(), m = b.size();

    a = " " + a;
    b = " " + b;

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i] == b[j])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j],
                               dp[i][j - 1]);
        }
    }

    dfs(n, m);

    cout << dp[n][m] << '\n';

    for (auto &s : ans)
        cout << s << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
}