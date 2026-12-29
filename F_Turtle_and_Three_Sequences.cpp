#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(n), c(n);
    map<int, unordered_set<int>> mp;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        mp[b[i]].insert(i);
    }
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }
    int ans = -1;
    for (int _ = 0; _ < 3000; _++){
        set<int> seen, idxs;
        int sum = 0;
        for (int i = 0; i < m && seen.size() < n; ++i){
            int idx = rng() % n;
            while (seen.count(idx)) idx = rng() % n;
            seen.insert(idx);
            if (mp[b[idx]].size() > 0) seen.insert(mp[b[idx]].begin(), mp[b[idx]].end());
            idxs.insert(idx);
        }
        int last = -1;
        if (seen.size() == n) continue;
        while (idxs.size() > 0){
            int i = *idxs.begin();
            if (a[i] < last) {
                sum = -1; break;
            }
            last = a[i];
            sum += c[i];
            idxs.erase(i);
        }
        ans = max(ans, sum);
    }


    cout << ans << endl;
    
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // #ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    // #endif
    int t = 1;
    // cin >> t;
    while (t--) solve();
}