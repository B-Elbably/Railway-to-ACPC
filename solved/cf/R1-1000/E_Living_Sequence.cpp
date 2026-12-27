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

bool check(int x){
    while (x){
        if (x % 10 == 4) return 0;
        x /= 10;
    }
    return 1;
}
vector<int> rem;


int p10[19];
int p9[19];

void precompute() {
    // int x = 3;
    // int cnt = (int)pow(10, x + 1) - (int)pow(10, x) + 1;
    // for (int i = (int)pow(10, x); i <= (int)pow(10, x + 1); ++i){
    //     if (check(i)){
    //         --cnt;
    //         // cout << cnt << ' ' << i << endl;
    //     }
    // }
    // cout << cnt;
    p10[0] = 1;
    for (int i = 1; i < 19; ++i) p10[i] = p10[i - 1] * 10;
    rem.push_back(1);
    for (int i = 0; i < 13; ++i){
        rem.push_back(9 * rem.back() + p10[rem.size()]);
    }
    p9[0] = 1;
    for (int x = 1; x <= 13; ++x) p9[x] = p10[x] - rem[x - 1];
}

void solve() {
    int n; cin >> n;
    int ans = 0;
    for (int x = 13; x >= 0; --x){
        int d = n / p9[x];
        n -= d * p9[x];
        if (d >= 4) d++;
        ans += d * p10[x];
    }
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();
    int t = 1;
    cin >> t;
    while (t--) solve();
}