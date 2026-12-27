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
    int n; cin >> n; 
    vector<int> a(n); 
    int sum = 1;
    for (int i = 0; i < n; i++) {
        cin >> a[i]; 
        sum += a[i];
    }
    vector<int> pre(n + 1, 0), suf(n + 1, 0);
    map<int, int> back;
    for (int i = 0; i < n; i++) {
        pre[i + 1] = pre[i] + a[i];
    }
    for (int i = n - 1; i >= 0; i--) {
        suf[i] = suf[i + 1] + a[i];
        back[suf[i]]++;
    }
    back[suf[0]]--;
    int ans = 0;
    int go = 0;
    for (int i = 0; i < n - 1; i++) {
        go += a[i];
        back[suf[i + 1]]--;
        // if (go + 1 == 0) continue;
        if (go + 1 == 0){
            if (sum == 0) {
                ans += n - i - 2;
            }
            continue;
        }
        if (sum % (go + 1)) continue;
        ans += back[sum / (go + 1) - 1];
    }
    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}