#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
// #define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

int ask(int x){
    cout << x << endl;
    int res; cin >> res;
    return res;
}

void solve() {
    int n; cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    int mex = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] == mex) {
            mex++;
        }
    }
    if (mex > n) {
        int res = ask(0);
        // cout << res << endl;
        return;
    }
    int y = mex;
    while (y != -1) {
        y = ask(y);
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
    cin >> t;
    while (t--) solve();
}