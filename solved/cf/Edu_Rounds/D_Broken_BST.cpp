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

const int INF = 1e9 + 20;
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
vector<int> val(N, -1), left_(N, -1), right_(N, -1);
vector<bool> child(N + 1);

set<int> s;

void dfs(int u, int mn, int mx) {
    if (u == -1) return;
    if (val[u] > mn && val[u] < mx) {
        s.insert(val[u]);
    }
    dfs(left_[u], mn, min(mx, val[u]));
    dfs(right_[u], max(mn, val[u]), mx);
}

void solve() {
    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i] >> left_[i] >> right_[i];
        if (left_[i] != -1) child[left_[i]] = true;
        if (right_[i] != -1) child[right_[i]] = true;
    }
    int root = 1;
    while (child[root]) root++; 
    dfs(root, -INF, INF);
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (s.find(val[i]) == s.end()) ans++;
    }
    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t; 
    while (t--) solve();
}