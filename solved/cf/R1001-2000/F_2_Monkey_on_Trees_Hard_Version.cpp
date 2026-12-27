#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

typedef tree<pair<int, int>, null_type, less<pair<int, int>>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;


#define int long long
// using int = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<int, int>;
using vi = vector<int>;
using vll = vector<int>;

#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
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

void solve() {
    int n, k; cin >> n >> k; 
    vector<int> a(n); 
    int x, h;
    for (int i = 0; i < n; i++) {
        cin >> x >> h;
        a[i] = x + h;
    }
    map<int, int> cnt;
    for (int i = 1; i < n - 1; i++) {
        if (a[i] <= a[0]) continue;
        if (a[i] >= a[n - 1]) continue;
        cnt[a[i]]++;
    } 
    for (auto [_, v] : cnt) {
        if (v <= k) {
            cout << -1 << endl;
            return;
        }
    }
    if (a[0] >= a[n - 1]) {
        cout << 0 << endl;
        return;
    }
    if (a[n - 1] - a[0] >= n) {
        cout << -1 << endl;
        return;
    }
     
    vector<int> q(n);
    // for (int j = 0; j <= k; j++) q[0] = k + 1;

    for (int i = 1; i < n - 1; i++) {
        if (a[i] <= a[0]) continue;
        if (a[i] >= a[n - 1]) continue;
        int idx = a[i] - a[0];
        if (q[idx - 1] > 0) {
            q[idx - 1]--;
            q[idx]++;
        }
    }

    if ((q[a[n - 1] - a[0] - 1]) <= k) {
        cout << -1 << endl;
    } else {
        cout << a[n - 1] - a[0] << endl;
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}