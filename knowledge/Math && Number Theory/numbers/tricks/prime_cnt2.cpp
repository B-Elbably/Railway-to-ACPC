#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

// Lehmer's formula: n <= 4 * 10^14 | Memory ~125 MB
// Call pcf::init() once in main() before queries
namespace pcf {
    const int32_t MAXN = 20000010;
    const int32_t MAX_PRIMES = 2000010;
    const int32_t PHI_N = 100000;
    const int32_t PHI_K = 100;

    int32_t len = 0;
    int32_t primes[MAX_PRIMES];
    int32_t pref[MAXN];
    int32_t dp[PHI_N][PHI_K];
    bitset<MAXN> f;

    void sieve(int32_t n) {
        f[0] = f[1] = true;
        for (int32_t i = 4; i <= n; i += 2) f[i] = true;
        for (int32_t i = 3; i * i <= n; i += 2)
            if (!f[i])
                for (int32_t j = i * i; j <= n; j += i << 1) f[j] = true;
        for (int32_t i = 1; i <= n; i++) {
            if (!f[i]) primes[len++] = i;
            pref[i] = len;
        }
    }

    void init() {
        sieve(MAXN - 1);
        for (int32_t n = 0; n < PHI_N; n++) dp[n][0] = n;
        for (int32_t k = 1; k < PHI_K; k++)
            for (int32_t n = 0; n < PHI_N; n++)
                dp[n][k] = dp[n][k - 1] - dp[n / primes[k - 1]][k - 1];
    }

    int isqrt(int x) {
        int r = sqrtl(x);
        while (r * r > x) --r;
        while ((r + 1) * (r + 1) <= x) ++r;
        return r;
    }

    int icbrt(int x) {
        int r = cbrtl(x);
        while (r * r * r > x) --r;
        while ((r + 1) * (r + 1) * (r + 1) <= x) ++r;
        return r;
    }

    // integers in [1, n] not divisible by the first k primes
    int phi(int n, int32_t k) {
        if (n < PHI_N && k < PHI_K) return dp[n][k];
        if (k == 0) return n;
        if (primes[k - 1] >= n) return n > 0;
        if (n < MAXN && (int)primes[k] * primes[k] > n) return pref[n] - k + 1;
        return phi(n, k - 1) - phi(n / primes[k - 1], k - 1);
    }

    // pi(n): count of primes <= n
    int Lehmer(int n) {
        if (n < 2) return 0;
        if (n < MAXN) return pref[n];
        int s = isqrt(n);
        int a = Lehmer(isqrt(s));
        int b = Lehmer(s);
        int c = Lehmer(icbrt(n));
        int res = phi(n, a) + (b + a - 2) * (b - a + 1) / 2;
        for (int i = a; i < b; i++) {
            int w = n / primes[i];
            res -= Lehmer(w);
            if (i < c) {
                int lim = Lehmer(isqrt(w));
                for (int j = i; j < lim; j++) res -= Lehmer(w / primes[j]) - j;
            }
        }
        return res;
    }

    // exact for n <= 4 * 10^14
    bool is_prime(int n) {
        if (n < 2) return false;
        if (n < MAXN) return !f[n];
        for (int i = 0; i < len && (int)primes[i] * primes[i] <= n; i++)
            if (n % primes[i] == 0) return false;
        return true;
    }

    int next_prime(int n) {
        for (++n; !is_prime(n); ++n) {}
        return n;
    }

    int prev_prime(int n) {
        for (--n; n >= 2; --n)
            if (is_prime(n)) return n;
        return -1;
    }

    int count_range(int L, int R) {
        return L > R ? 0 : Lehmer(R) - Lehmer(L - 1);
    }

    vector<int> primes_in_range(int L, int R) {
        L = max(L, 2LL);
        vector<int> res;
        if (L > R) return res;
        vector<char> good(R - L + 1, 1);
        for (int i = 0; i < len && (int)primes[i] * primes[i] <= R; i++) {
            int p = primes[i];
            for (int j = max(p * p, (L + p - 1) / p * p); j <= R; j += p) good[j - L] = 0;
        }
        for (int v = L; v <= R; v++)
            if (good[v - L]) res.push_back(v);
        return res;
    }

    // 1-indexed (k >= 1)
    int nth_prime(int k) {
        if (k <= len) return primes[k - 1];
        double a = log((double)k), b = log(a);
        int x = k * (a + b - 1 + (b - 2) / a);
        int c = Lehmer(x);
        const int B = 1 << 18;
        if (c < k) {
            for (int L = x + 1;; L += B) {
                vector<int> v = primes_in_range(L, L + B - 1);
                if (c + (int)v.size() >= k) return v[k - c - 1];
                c += v.size();
            }
        }
        for (int R = x;; R -= B) {
            vector<int> v = primes_in_range(R - B + 1, R);
            if (c - (int)v.size() < k) return v[v.size() - 1 - (c - k)];
            c -= v.size();
        }
    }

    // {prime, exponent} pairs, n <= 4 * 10^14
    vector<pair<int, int>> factorize(int n) {
        vector<pair<int, int>> res;
        for (int i = 0; i < len && (int)primes[i] * primes[i] <= n; i++) {
            if (n % primes[i]) continue;
            int e = 0;
            while (n % primes[i] == 0) n /= primes[i], e++;
            res.push_back({primes[i], e});
        }
        if (n > 1) res.push_back({n, 1});
        return res;
    }

    int count_divisors(int n) {
        int res = 1;
        for (auto [p, e] : factorize(n)) res *= e + 1;
        return res;
    }

    // count of p * q <= n (primes p <= q)
    int semiprimes(int n) {
        int res = 0;
        for (int i = 0; i < len && (int)primes[i] * primes[i] <= n; i++)
            res += Lehmer(n / primes[i]) - i;
        return res;
    }

    // count of numbers <= n with 4 divisors: p * q (p < q) or p^3
    int four_divisors(int n) {
        return semiprimes(n) - Lehmer(isqrt(n)) + Lehmer(icbrt(n));
    }
}

void solve() {
    int n;
    cin >> n;
    cout << pcf::Lehmer(n) << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // #ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    // #endif

    pcf::init();

    int t = 1;
    // cin >> t;
    while (t--) solve();
}