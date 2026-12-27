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

int ask(int u, int v){
    cout << "? " << u << " " << v << '\n';
    cout.flush();
    int res; cin >> res;
    return res;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), pos(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
    }

    int u = 0;
    for (int v = 1; v <= n; v++) {
        if (!pos[v]) { u = v; break; }
    }

    if (u) {
        int res = ask(u, 1 + (u == 1));
        if (res) cout << "! B\n";
        else cout << "! A\n";
    } else {
        int i = pos[1], j = pos[n];
        int d1 = ask(i, j);
        int d2 = ask(j, i);
        if (d1 == d2 && d1 >= n - 1) cout << "! B\n";
        else cout << "! A\n";
    }

    cout.flush();
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
}