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
    int n, sum;
    cin >> n >> sum;
    
    int mn = n * (n + 1) / 2;
    if (mn > sum) {
        cout << -1 << endl;
        return;
    }
    
    vector<int> ans(n);
    for (int i = 1; i <= n; i++) {
        ans[i - 1] = i;
    }
    int diff = sum - mn;
    int add = diff / n;
    int rem = diff % n;

    for (int i = 0; i < n; i++) {
        ans[i] += add;
    }
    for (int i = n - 1; rem; i--){
        ans[i]++;
        rem--;
    }
    for (int i = 0; i < n; i++) {
        cout << ans[i] << " ";
    }
    cout << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}