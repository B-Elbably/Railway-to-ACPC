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

struct item {
    int val, add;    
};

bool cmp(item const& l, item const& r){
    return l.val > r.val;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x: a) cin >> x;
    for (int i = 0; i < n; ++i) a[i] += i;

    priority_queue<item, vector<item>, decltype(&cmp)> q(&cmp);
    for (int i = 1; i < n; ++i){
        item o;
        o.val = a[i];
        o.add = i;
        q.push(o);
    }

    set<int> reach = {n};
    int ans = n;
    while (!q.empty()){
        item u = q.top();
        q.pop();
        if (reach.count(u.val)){
            reach.insert(u.val + u.add);
            ans = max(ans, u.val + u.add);
        }
    }

    cout << ans << "\n";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
}