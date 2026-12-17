using ll = long long;

const int N = 2e5 + 10;
ll tr[N];
int n;

int lowbit(int x)
{
    return x & -x;
}

void update(int x, ll k)
{
    for (int i = x; i <= n; i += lowbit(i))
        tr[i] += k;
}

ll ask(int x)
{
    ll sum = 0;
    for (int i = x; i > 0; i -= lowbit(i))
        sum += tr[i];

    return sum;
}

int kth(ll k)
{
    int pos = 0;
    ll sum = 0;

    for (int d = 1 << 20; d; d >>= 1)
    {
        int nxt = pos + d;

        if (nxt <= n && sum + tr[nxt] < k)
        {
            pos = nxt;
            sum += tr[nxt];
        }
    }

    return pos + 1;
}