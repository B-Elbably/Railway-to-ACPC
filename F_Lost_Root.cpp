#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
// #define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

string ask(int a, int b, int c){
    cout << "? " << a << " " << b << " " << c << endl;
    string s; cin >> s;
    return s;
}

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n, k;
    cin >> n >> k;
    int h = 0;
    int sum = 1, p = 1;
    while (sum < n) {
        p *= k;
        sum += p;
        h++;
    }
    vector<int> candy(n + 1, 1);
    vector<int> path;
    int u, v;
    for (int i = 0; i < 55; ++i) {
        u = rng() % n + 1;
        while (candy[u] == 0) u = rng() % n + 1;
        v = rng() % n + 1;
        while (candy[v] == 0 || u == v) v = rng() % n + 1;
        path.clear();
        for (int w = 1; w <= n; ++w) {
            if (w == u || w == v) continue;
            if (ask(u, w, v) == "Yes") {
                path.push_back(w);
                candy[w] = 0;
            }
        }
        if ((int)path.size() == 2 * h - 1) break;
    }
    for (int x : path) {
        int cnt = 0;
        for (int y : path) {
            if (y == x) continue;
            if (ask(u, y, x) == "Yes") cnt++;
        }
        if (cnt == h - 1) {
            cout << "! " << x << endl;
            return;
        }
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