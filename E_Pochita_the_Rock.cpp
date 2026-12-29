#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
// #define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

int ask(int i, int j) {
    cout << "? " << i << " " << j << endl;
    int res; cin >> res;
    return res;
}

// random generator [1, n]
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    int n;
    cin >> n;
    vector<int> candy, zeros;

    for (int i = 2; i <= n; i++) {
        if (ask(1, i) == 1) candy.push_back(i);
        else zeros.push_back(i);
    }

    if (zeros.empty()) {
        cout << "! 1" << endl;
        return;
    }

    while (candy.size() > 1 && !zeros.empty()) {
        if (ask(zeros.back(), candy.back()) == 0) candy.pop_back();
        else zeros.pop_back();
    }

    cout << "! " << candy.back() << endl;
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