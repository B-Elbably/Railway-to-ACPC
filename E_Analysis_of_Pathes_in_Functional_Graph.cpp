#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

const int N = 1e5 + 5, LOG = 34;
int sum[LOG][N], mn[LOG][N], cur[LOG][N];


void solve() {
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i) {
        cin >> cur[0][i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> sum[0][i];
        mn[0][i] = sum[0][i];
    }
    for (int j = 1; j < LOG; ++j) {
        for (int i = 0; i < n; ++i) {
            cur[j][i] = cur[j - 1][cur[j - 1][i]];
            sum[j][i] = sum[j - 1][i] + sum[j - 1][cur[j - 1][i]];
            mn[j][i] = min(mn[j - 1][i], mn[j - 1][cur[j - 1][i]]);    
        }
    }
    for (int i = 0; i < n; ++i) {
        int steps = 0, u = i, sm = 0, mn_ = INF;
        for (int j = LOG - 1; j >= 0; --j) {
            if (steps + (1LL << j) <= k) {
                sm += sum[j][u];
                mn_ = min(mn_, mn[j][u]);
                u = cur[j][u];
                steps += (1LL << j);
            }
        }
        cout << sm << " " << mn_ << endl;
    }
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