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

const int INF = 1e9;
const int LINF = 4e18;
const int MOD = 1e9 + 7;  // or 998244353

void precompute() {
}

void solve() {
    int n;
    cin >> n;
    vector<int> b(n), a(n);
    map<int, int> freq1, freq2;
    for (int &x: a) cin >> x, freq1[x]++;
    for (int &x: b) cin >> x, freq2[x]++;

    int ans = 0;
    for (int i = 1; i <= 5; ++i) {
        if ((freq1[i] + freq2[i]) & 1) {
            cout << -1;
            return;
        }
        ans += abs(freq1[i] - freq2[i]);
    }
    cout << (ans + 3) / 4;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;
    while (t--) solve();
}