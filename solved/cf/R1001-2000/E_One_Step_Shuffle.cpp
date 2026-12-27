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
#define sz(x) (int)(x).size()
#define pb push_back
#define F first
#define S second
#define endl '\n'

const int INF = 1e17;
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
int n;
vector<int> a; 
const int N = 2e5 + 5;
int dp[N][2];

int go(int i, int ok) {
    if (i == n - 1) return 0;
    int &ret = dp[i][ok];
    if (~ret) return ret;
    ret = abs(a[i - ok] - a[i + 1]) + go(i + 1, 0);

    if (i + 2 < n) {
        ret = min(ret, 
            abs(a[i - ok] - a[i + 2]) 
            + abs(a[i + 2] - a[i + 1]) 
            + go(i + 2, 1)
        );
    }
    return ret;
}

void solve() {
    cin >> n;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        dp[i][0] = dp[i][1] = -1;
        cin >> a[i];
    }
    int ans = go(0, 0);
    if (n >= 2) {
        ans = min(ans, abs(a[1] - a[0]) + go(1, 1));
    }
    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}