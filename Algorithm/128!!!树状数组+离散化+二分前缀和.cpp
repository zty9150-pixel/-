/*
题目：CSES - Concert Tickets（音乐会门票）

题目描述：
有 n 张门票和 m 位顾客，每张门票有一个价格 hi。
每位顾客依次给出能够接受的最高价格 ti。
为其分配一张价格不超过 ti 且价格最高的剩余门票。
门票售出后不可再次出售，无满足条件的门票则输出 -1。

做法一：multiset（平衡树）
1. 使用 multiset 保存所有门票价格，允许重复。
2. upper_bound(ti) 找到第一个大于 ti 的元素。
3. 若迭代器等于 begin()，则输出 -1。
4. 否则迭代器减 1，输出对应票价并 erase(it)。

也可以使用 map 保存票价及剩余数量，
当某种票价的剩余数量为 0 时删除对应节点。

时间复杂度：O((n+m)logn)
空间复杂度：O(n)


做法二：权值树状数组 + 离散化 + 二分
1. 使用 map 统计每种票价的数量，并按照票价升序离散化。
2. val 保存原始票价，树状数组维护每种票价的剩余数量。
3. upper_bound 找到预算范围对应的最大离散化下标 j。
4. k = ask(j)，表示预算范围内的剩余票数。
5. 若 k == 0，则输出 -1。
6. 二分寻找第一个满足 ask(mid) >= k 的位置 pos。
7. 输出 val[pos-1]，执行 update(pos,-1)。

原理：
剩余票数非负，因此前缀和单调不减。
已经售空的位置不会增加前缀和，
寻找第一个前缀和等于 k 的位置即可跳过售空位置。

时间复杂度：O(nlogn + mlog²n)
空间复杂度：O(n)


做法三：权值树状数组 + 离散化 + 倍增
在做法二的基础上，使用树状数组倍增替代前缀和二分。

1. 通过 ask(j) 得到预算范围内的剩余票数 k。
2. 从高位到低位枚举跳跃长度 d（2 的整数次幂）。
3. 尝试跳跃至 nxt = pos+d。
4. 若 nxt 合法且 sum+tr[nxt] < k，则接受跳跃：
       pos = nxt;
       sum += tr[nxt];
5. 最终 pos+1 即为第一个前缀和 >= k 的位置。
6. 输出对应票价，并更新树状数组。

倍增原理：
由于 pos 始终是 2*d 的倍数，因此：
    lowbit(pos+d) = d
    ask(pos+d) = ask(pos) + tr[pos+d]

树状数组本身按照 2 的整数次幂划分区间，
倍增可以从左向右直接拼接区间块，复用已有前缀和，
将单次查找复杂度从 O(log²n) 优化至 O(logn)。

时间复杂度：O((n+m)logn)
空间复杂度：O(n)


总结：
本题本质为动态有序集合中的前驱查询与单点删除。
multiset 实现最简单，树状数组倍增更具有学习价值。

核心知识点：
平衡树、离散化、权值树状数组、动态第 k 小、倍增查找。
*/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 3e5 + 10;
int t[N];

int lowbit(int x)
{
    return x & -x;
}

void update(int x, int k)
{
    for (int i = x; i < N; i += lowbit(i))
        t[i] += k;
}

int ask(int x)
{
    int sum = 0;

    for (int i = x; i > 0; i -= lowbit(i))
        sum += t[i];

    return sum;
}

int kth(int k, int n)
{
    int pos = 0;

    for (int d = 1 << 20; d; d >>= 1)
    {
        int nxt = pos + d;

        if (nxt <= n && t[nxt] < k)
        {
            pos = nxt;
            k -= t[nxt];
        }
    }

    return pos + 1;
}

void solve()
{
    int n, m;
    cin >> n >> m;

    map<int, int> mp;
    vector<int> val;

    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        mp[x]++;
    }

    for (auto &[k, v] : mp)
    {
        val.push_back(k);
        update(val.size(), v);
    }

    while (m--)
    {
        int k;
        cin >> k;

        int j = upper_bound(val.begin(), val.end(), k) - val.begin();

        int pre = ask(j);

        if (pre == 0)
        {
            cout << -1 << '\n';
            continue;
        }

        int pos = kth(pre, val.size());

        cout << val[pos - 1] << '\n';
        update(pos, -1);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}