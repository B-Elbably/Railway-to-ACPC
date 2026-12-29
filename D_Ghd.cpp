#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

vector<int> divisors(int n) {
    vector<int> res;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            res.push_back(i);
            if (i != n / i) res.push_back(n / i);
        }
    }
    sort(all(res));
    return res;
}

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n; cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int ans = 1;
    unordered_set<int> seen;
    for (int _ = 0; _ < 10; ++_){
        int x = a[rng() % n];
        auto divs = divisors(x);
        int m = divs.size();
        unordered_map<int, int> freq;
        for (int i = 0; i < n; ++i) {
            freq[gcd(a[i], x)]++;
        }
        for (int i = m - 1; i >= 0; --i){
            if (divs[i] <= ans) break;
            int cnt = 0;
            for (auto [g, v]: freq){
                if (g % divs[i] == 0) cnt += v;
            }
            if ((n + 1) / 2 <= cnt) {
                ans = divs[i];
                break;
            }
        }
    }
    cout << ans << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // #ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    // #endif
    int t = 1;
    // cin >> t;
    while (t--) solve();
}