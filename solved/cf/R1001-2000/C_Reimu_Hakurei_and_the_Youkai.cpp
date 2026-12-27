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
    int n, x; 
    cin >> n >> x; 
    vector<int> a(n);
    map<int, int> mp;
    int mx1 = 0, mx2 = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        a[i] = (a[i] + x - 1) / x;
        mp[a[i]]++;
        if (a[i] > mx1) {
            mx2 = mx1;
            mx1 = a[i];
        } else if (a[i] > mx2) {
            mx2 = a[i];
        }
    }
    mp[mx1]--;
    if (mp[mx1] == 0) mp.erase(mx1);
    int add = 0;
    int power = 0;
    for (auto [k, v]: mp) {
        power = max(power, k - 1);  
        add += max(0LL, min(v, mx2 - power));
        power += v;
    }
    
    cout << mx2 - add << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}