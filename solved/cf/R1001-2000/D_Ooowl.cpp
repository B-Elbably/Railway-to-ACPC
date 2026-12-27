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

string s; 
int calc(int last, int k){
    int cnt = 0;
    last = max(last, 0ll);
    for (int i = 0; i < last; ++i) {
        if (s[i] == 'o') cnt++;
        else {
            if (k <= 0) continue;
            cnt++;
            k --;
        }
    }
    return cnt;
}

void solve() {
    int n, k; cin >> n >> k; 
    cin >> s;

    int l_idx = n - 1;
    while (l_idx >= 0 && s[l_idx] != 'l') l_idx--;
    int w_idx = l_idx;
    while (w_idx >= 0 && s[w_idx] != 'w') w_idx--;
    int ww = n - 2;
    while (ww >= 0 && s[ww] != 'w') ww--;
    // int cnt = 0;
    // cout << l_idx << " " << w_idx << endl;
    // for (int i = 0; i < w_idx; ++i) {
    //     if (s[i] == 'o') cnt++;
    // }
    int add = calc(w_idx, k);
    if (k >= 1)
    {
        add = max(add, calc(l_idx - 1, k - 1));
        add = max(add, calc(ww, k - 1));
    }
    if (k >= 2)
        add = max(add, calc(n - 2, k - 2));

    if (!add){
        cout << 0 << endl;
        return;
    } 
    cout << add + 2 << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}