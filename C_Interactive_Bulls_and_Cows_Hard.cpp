#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
// #define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;

pair<int, int> ask(string s){
    cout << s << endl;
    int bulls, cows;
    cin >> bulls >> cows;
    return {bulls, cows};
}

vector<string> candy;
void generate(){
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (i == j) continue;
            for (int k = 0; k < 10; ++k) {
                if (k == i || k == j) continue;
                for (int l = 0; l < 10; ++l) {
                    if (l == i || l == j || l == k) continue;
                    string s = "";
                    s += (char)(i + '0');
                    s += (char)(j + '0');
                    s += (char)(k + '0');
                    s += (char)(l + '0');
                    candy.push_back(s);
                }
            }
        }
    }
}

pair<int, int> score(string s, string t) {
    int bulls = 0, cows = 0;
    for (int i = 0; i < 4; ++i) {
        if (s[i] == t[i]) bulls++;
    }
    for (char c : s) {
        if (t.find(c) != string::npos) cows++;
    }
    return {bulls, cows - bulls};
}

void filter(string guess, int bulls, int cows) {
    vector<string> new_candy;
    for (string s : candy) {
        auto [b, c] = score(guess, s);
        if (b == bulls && c == cows) {
            new_candy.push_back(s);
        }
    }
    candy = new_candy;
}

string guess() {
    if (candy.size() <= 2) return candy[0];
    string best = candy[0];
    int best_worst = 1e9;
    for (string g : candy) {
        int cnt[25] = {};
        int worst = 0;
        for (const string& s : candy) {
            auto [b, c] = score(g, s);
            worst = max(worst, ++cnt[b * 5 + c]);
            if (worst >= best_worst) break;
        }
        if (worst < best_worst) {
            best_worst = worst;
            best = g;
        }
    }
    return best;
}

void solve() {
    generate();
    int n = candy.size();
    for (int i = 0; i < 7; ++i){
        string g = guess();
        auto [bulls, cows] = ask(g);
        filter(g, bulls, cows);
    }
    cout << candy[0] << endl;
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