#include <bits/stdc++.h>
using namespace std;

#define int long long
// using int = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<int, int>;
using vi = vector<int>;
using vll = vector<int>;

#define all(x) (x).begin(), (x).end()
// #define sz(x) (int)(x).size()
#define pb push_back
#define F first
#define S second
#define endl '\n'

const int INF = 1e9;
const int LINF = 4e18;
const int MOD = 1e9 + 7;  // or 998244353

void precompute() {
}

int ask(int u, int v) {
    cout.flush();
    int res;
    cin >> res;
    return res;
}

const int N = 1e5 + 5;

int n;
vector<int> a[N], val(N), ans(N), vis(N), sz(N), mx(N), sm(N); 
vector<map<int, int>> mp(N);

void dfs(int u, int p) {
    mp[u][val[u]] = 1;
    mx[u] = 1;
    sm[u] = val[u];

    for (int v : a[u]) {
        if (v == p) continue;
        dfs(v, u);

        if (mp[v].size() > mp[u].size()) {
            swap(mp[u], mp[v]);
            swap(mx[u], mx[v]);
            swap(sm[u], sm[v]);
        }

        for (auto [c, k] : mp[v]) {
            mp[u][c] += k;
            int cnt = mp[u][c];
            if (cnt > mx[u]) mx[u] = cnt, sm[u] = c;
            else if (cnt == mx[u]) sm[u] += c;
        }
        mp[v].clear();
    }
    ans[u] = sm[u];
}

void solve() {
    cin >> n; 
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
    }
    int u, v; 
    for (int i = 1; i < n; i++) {
        cin >> u >> v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    dfs(1, 0); 
    for (int i = 1; i <= n; ++i) cout << ans[i] << " ";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t; 
    while (t--) solve();
}