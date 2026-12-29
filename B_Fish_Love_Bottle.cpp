#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

bool between(int x, int l, int r){
    return x >= l && x <= r;
}

void solve() {
    int n, m; cin >> n >> m;
    int l1, r1; cin >> l1 >> r1;
    int l2, r2; cin >> l2 >> r2;
    
    if (l1 + 1 > n) {
        cout << "Cat\n";
        return;
    }
    if (l2 + 1 > m + l1) {
        cout << "Fish\n";
        return;
    }
    int diff = -l1 + l2;
    
    if (diff > 0 || (diff == 0 && n - l1 > m)) {
        cout << "Fish\n";
    } else {
        cout << "Cat\n";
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