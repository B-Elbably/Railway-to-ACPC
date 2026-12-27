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

const int INF = 1e9;
const int LINF = 4e18;
const int MOD = 1e9 + 7;  // or 998244353

void precompute() {
}

void solve() {
    int r, c, n, k;
    cin >> r >> c >> n >> k;
    vector<vector<int>> a(r + 1, vector<int>(c + 1));
    for (int i = 0; i < n; ++i){
        int x, y;
        cin >> x >> y;
        a[x][y]++;
    }
    vector<vector<int>> pref;
    pref.assign(r + 1, vector<int>(c + 1, 0));
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++)
            pref[i][j] = a[i][j] 
                        + pref[i - 1][j] + pref[i][j - 1] 
                        - pref[i - 1][j - 1];

    int ans = 0;
    for (int x1 = 1; x1 <= r; x1++){
        for (int y1 = 1; y1 <= c; y1++){
            for (int x2 = x1; x2 <= r; x2++){
                for (int y2 = y1; y2 <= c; y2++){
                    
                    ans += (pref[x2][y2] - pref[x1 - 1][y2] - pref[x2][y1 - 1] + pref[x1 - 1][y1 - 1] >= k);

                }
            }
        }
    }
    cout << ans;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;
    while (t--) solve();
}