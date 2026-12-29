#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<int> p1(n + 1, 0), p2(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        p1[i] = p1[i - 1] + (a[i - 1] == 1 ? 1 : -1);
        p2[i] = p2[i - 1] + (a[i - 1] <= 2 ? 1 : -1);
    }

    vector<int> suf(n + 1, -INF);
    for (int i = n - 1; i >= 1; --i) {
        suf[i] = max(suf[i + 1], p2[i]);
    }

    for (int i = 1; i < n - 1; ++i) {
        if (p1[i] >= 0 && suf[i + 1] >= p2[i]) {
            cout << "YES" << endl;
            return;
        }
    }
    cout << "NO" << endl;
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