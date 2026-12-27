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
    int k, n;
    cin >> n >> k;
    a.resize(n);
    map<int, int> mp;
    for (auto &x : a) cin >> x, mp[x]++;
    int rem = 0;

    for (int i = 0; i <= n + 1; ++i){
        if (!mp.count(i)) {
            cout << i << endl;
            return;
        }
        rem += max(0LL, mp[i] - k);
        if (mp[i] >= k) continue;
        if (mp[i] + rem >= k) {
            rem -= k - mp[i];
            continue;
        }
        cout << i << endl;
        return;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
    return 0;
}