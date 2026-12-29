#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
// #define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

int ask(int i, bool flag){
    char c = flag ? '>' : '?';
    cout << c << " " << i << endl;
    int res;
    cin >> res;
    return res;
}

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n; cin >> n;
    int l = 1, r = 1e9 + 1;
    int cnt = 60;
    while (l < r){
        cnt--;
        int m = (l + r) / 2;
        int res = ask(m, true);
        if (res) l = m + 1;
        else r = m;
    }
    int mx = l, d = 0;
    set<int> seen;
    for (int i = 0; i < min(cnt, n); ++i){
        int x = rng() % n + 1;
        while (seen.count(x)) x = rng() % n + 1;
        seen.insert(x);
        d = gcd(d, abs(mx - ask(x, false)));
    }
    int x1 = mx - d * (n - 1);
    cout << "! " << x1 << " " << d << endl;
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