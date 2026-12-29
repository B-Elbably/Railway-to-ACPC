#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

void solve() {
    int n; cin >> n;
    vector<int> a(n), b(n), pos(n + 1, -1), rem;
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (pos[a[i]] == -1) {
            b[i] = a[i];
            pos[a[i]] = i;
            cnt++;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (pos[i] == -1) rem.push_back(i);
    }
    for (int i = 0; i < n; ++i) {
        if (b[i] == 0) {
            b[i] = rem.back();
            rem.pop_back();
            if (b[i] == i + 1) {
                swap(b[i], b[pos[a[i]]]);
                pos[a[i]] = i;
            }
        }
    }

    cout << cnt << endl;
    for (int i = 0; i < n; ++i) {
        cout << b[i] << " ";
    } cout << endl;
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