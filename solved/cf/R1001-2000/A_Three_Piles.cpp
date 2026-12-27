#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define pb push_back
#define F first
#define S second

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1e9 + 7;  // or 998244353

void precompute() {
}

void solve() {
    int a, b, c;
    cin >> a >> b >> c;
    if (a + 1 == b && b + 1 == c){
        cout << "YES\n";
    } else if  (b + 1 == c && c + 1 == a){
        cout << "YES\n";
    } else if (c + 1 == a && a + 1 == b){
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) solve();
}