#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

// vector<int> divisors(int n){
//     vector<int> res;
//     for (int i = 1; i * i <= n; ++i) {
//         if (n % i == 0) {
//             res.push_back(i);
//             if (i != n / i) res.push_back(n / i);
//         }
//     }
//     return res;
// }

void solve() {
    int n; cin >> n;
    // auto divs = divisors(n);
    vector<char> ans(n, 'a');
    int k = 2;
    while (n % k == 0) k++;
    for (int i = 0; i < n; ++i) {
        ans[i] = 'a' + (i % k);
    }

    for (char c : ans) cout << c;
    cout << endl;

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