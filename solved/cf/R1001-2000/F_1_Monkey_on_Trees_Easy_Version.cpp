#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

typedef tree<pair<int, int>, null_type, less<pair<int, int>>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;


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
    int n; cin >> n; 
    vector<int> a(n); 
    int x, h;
    for (int i = 0; i < n; i++) {
        cin >> x >> h;
        a[i] = x + h;
    }
    vector<int> st = {a[0]};
    for (int i = 1; i < n; ++i) {
        if (a[i] == st.back() + 1) 
            st.push_back(a[i]);
    }
    
    if (a[n - 1] > st.back() + 1) {
        cout << -1 << endl;
        return;
    }
    cout << max(0LL, a[n - 1] - a[0]) << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}