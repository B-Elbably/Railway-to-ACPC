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


int xx, yy, m;
vector<char> s; 
int memo[55][105][105];

int go(int i, int x, int y){
    if (i == m || x + y == 0) return x + y;
    int &ret = memo[i][x][y];
    if (~ret) return ret;
    ret = x + y;
    if (s[i] == '+') {
        if (x) ret = max(ret, go(i + 1, x - 1, y + 1));
        if (y) ret = max(ret, go(i + 1, x, y + 1));
    } else {
        if (x) ret = max(ret, go(i + 1, x - 1, y));
        if (y) ret = max(ret, go(i + 1, x + 1, y - 1));
    }
    return ret;
}

void solve() {
    cin >> xx >> yy >> m;
    s.resize(m);
    for (int i = 0; i < m; i++) {
        cin >> s[i]; 
    }
    memset(memo, -1, sizeof(memo));
    cout << go(0, xx, yy) << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t; 
    while (t--) solve();
}