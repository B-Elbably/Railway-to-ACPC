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
        int n, m;
        cin >> n >> m;
        vector<int> a(n), b(m);
        for (int &x: a) cin >> x;
        for (int &x: b) cin >> x;

        int o1 = 0, e1= 0;
        int o2 = 0 ,e2 = 0;
        for (int x:a){
            o1 += x & 1;
            e1 += 1 - (x & 1);
        }
        for (int x:b){
            o2 += x & 1;
            e2 += 1 - (x & 1);
        }
        cout << min(e1, o2) +  min(e2, o1);

    }

    int main() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
        int t = 1;
        // cin >> t;
        while (t--) solve();
    }