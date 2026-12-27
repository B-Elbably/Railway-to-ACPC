#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

vector<int> a;
const int N = 5e5 + 5;
vector<int> adj[N];
int par[N], dep[N];

int n, m;
void reset() {
    for (int i = 0; i < n; ++i){
        adj[i].clear();
        par[i] = -1;
        dep[i] = -1;
    }
}

void bfs(){
    queue<int> q;
    dep[n] = 0;
    q.push(n);
    while (!q.empty()){
        int u = q.front(); q.pop();
        if (u == 1) continue;
        for (int w : adj[u]){
            if (~dep[w]) continue;
            dep[w] = dep[u] + 1;
            q.push(w);
        }
    }
}

void solve() {
    cin >> n >> m;
    reset();
    for (int i = 0; i < n - 1; ++i){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    bfs();
    vector<int> vv(m);
    int ans = dep[1];
    int v;
    for (int i = 0; i < m; ++i){
        cin >> v;
        ans = max(ans, dep[v] + 1);
    }
    cout << ans << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
    return 0;
}