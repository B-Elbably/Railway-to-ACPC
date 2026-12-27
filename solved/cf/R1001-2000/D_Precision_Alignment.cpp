#include <bits/stdc++.h>
using namespace std;

#define int long long
// using ll = long long;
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

const int INF = 1e9;
const int LINF = 4e18;
const int MOD = 1e9 + 7;  // or 998244353

void precompute() {
}
int n, k;
vector<vector<int>> a;

bool can(int mid){
    int cnt = 0;
    for (int i = 0; i < n; ++i){
        int x = a[i][0];
        int y = a[i][1];
        int z = a[i][2];
        int sum = x + y + z;
        if (sum >= mid) continue;
        int need = mid - sum;

        if (x <= y && y <= z){
            int d = min(y - x, z - y) + 1;
            need += d * 2;            
        }
        if (cnt + need > k) return false;
        cnt += need;
    }
    return true;
}

void solve() {
    cin >> n >> k;
    a.resize(n, vector<int>(3));
    int l = -2e18, r = 2e18;
    for (int i = 0; i < n; i++) {
        cin >> a[i][0] >> a[i][1] >> a[i][2];
        if (a[i][0] == a[i][1] && a[i][1] == a[i][2]) {
            r = min(r, a[i][0] * 3);
        }
    }
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (!can(mid)) {
            r = mid - 1;
        } else {
            ans = mid;
            l = mid + 1;
        }
    }
    cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
}