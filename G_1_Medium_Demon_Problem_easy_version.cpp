#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

void solve() {
    int n; cin >> n;
    vector<int> a(n+1), in(n+1), out(n+1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        in[a[i]]++;
        out[i]++;
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (in[i] == 0) q.push(i);
    }
    int ans = 0;
    while (!q.empty()) {
        int m = q.size();
        ans++;
        for (int i = 0; i < m; ++i) {
            int v = q.front(); q.pop();
            in[a[v]]--;
            if (in[a[v]] == 0) q.push(a[v]);
            a[v] = -1;
        }
    }
    cout << ans + 2 << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // #ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    // #endif
    int t = 1;
    cin >> t;
    while (t--) solve();
}