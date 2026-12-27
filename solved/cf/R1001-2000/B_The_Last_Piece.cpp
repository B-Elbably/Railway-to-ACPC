#include <bits/stdc++.h>
using namespace std;

#define int unsigned long long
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
    string s;
    cin >> s;
    int n = sz(s);
    if (s[n - 1] == 'L') {
        cout << -1 << endl;
        return;
    }
    int ans = 1;
    for (int i = n; i-- > 0;) {
        if (s[i] == 'S') ans *= 2;
        ans++;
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