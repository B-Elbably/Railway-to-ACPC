#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

struct BlockCutTree {
    int n, timer = 0;
    vector<vector<int>> adj, kids;
    vector<int> tin, low, tout;

    BlockCutTree(int n) : n(n), adj(n + 1), kids(n + 1),
                          tin(n + 1), low(n + 1), tout(n + 1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u) {
        tin[u] = low[u] = ++timer;
        for (int v : adj[u]) {
            if (tin[v]) {
                low[u] = min(low[u], tin[v]);
                continue;
            }
            kids[u].push_back(v);
            dfs(v);
            low[u] = min(low[u], low[v]);
        }
        tout[u] = timer;
    }

    // piece of x after removing c (0 = the parent's side)
    int side(int c, int x) {
        if (tin[x] < tin[c] || tin[x] > tout[c]) return 0;
        auto it = upper_bound(all(kids[c]), x,
            [&](int x, int k) { return tin[x] < tin[k]; });
        int k = *prev(it);
        return low[k] >= tin[c] ? k : 0;
    }
};

void solve() {
    int n, m, q;
    cin >> n >> m >> q;
    BlockCutTree bct(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        bct.add_edge(u, v);
    }
    bct.dfs(1);

    while (q--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (c == a || c == b || bct.side(c, a) != bct.side(c, b))
            cout << "NO" << endl;
        else
            cout << "YES" << endl;
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}