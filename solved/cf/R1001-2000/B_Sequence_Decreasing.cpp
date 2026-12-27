#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

vector<int> a;

int mex(vector<int> &v) {
    sort(all(v));
    v.erase(unique(all(v)), v.end());
    int ans = 0;
    for (auto x : v) {
        if (x == ans) ans++;
        else break;
    }
    return ans;
}

void solve() {
    int n;
    cin >> n;
    a.resize(n);
    int mn = LLONG_MAX;
    for (auto &x : a) cin >> x, mn = min(mn, x);
    if (mn > n - 1) {
        cout << 0 << endl;
        return;
    }
    cout << n << endl;    
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
    return 0;
}