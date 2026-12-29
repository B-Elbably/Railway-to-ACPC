#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

int r;
bool check(int x, int y) {
    return (x * x + y * y >= r * r) && (x * x + y * y < (r + 1) * (r + 1));
}
void brute(){
    int cnt = 0;
    for (int i = -r - 1; i <= r + 1; ++i){
        for (int j = -r - 1; j <= r + 1; ++j){
            if (check(i, j)) cnt++;
        }
    }
    cout << cnt << endl;
}

void solve() {
    cin >> r;    
    // brute();
    // int lo = 1, hi = 1e6;
    // while (lo < hi){
    //     int mid = (lo + hi) / 2;
    //     if (check(r, mid)) lo = mid + 1;
    //     else hi = mid;
    // }
    // int ans = lo * 8 - 4;
    // if (check(r, r)) ans -= 4;
    // cout << ans << endl;
    int ans = 0;
    for (int x = 1; x <= r; ++x){
        int rem = (r + 1) * (r + 1) - x * x;
        int y = sqrt(rem) + 1;
        while (!check(x, y)) y--;
        while (y >= 0 && check(x, y)) ans += 4, y--;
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
    cin >> t;
    while (t--) solve();
}