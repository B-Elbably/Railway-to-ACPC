#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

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

// Lucy's Algorithm: counts primes <= n
// Time: O(n^(3/4) / log n) | Space: O(sqrt(n))
struct PrimeCount {
    int n, r;
    vector<int> S_large, S_small;
    vector<int> primes;                         // all primes <= sqrt(n)

    PrimeCount(int n) : n(n), r(0) {
        if (n < 2) return;
        r = isqrt(n);
        S_large.resize(r + 1);
        S_small.resize(r + 1);
        for (int i = 1; i <= r; ++i) {
            S_large[i] = n / i - 1;
            S_small[i] = i - 1;
        }
        for (int p = 2; p <= r; ++p) {
            if (S_small[p] == S_small[p - 1]) continue;
            primes.push_back(p);
            int pcnt = S_small[p - 1];
            int q = p * p;
            int max_i = min(r, n / q);
            for (int i = 1; i <= max_i; ++i) {
                int d = i * p;
                S_large[i] -= ((d <= r) ? S_large[d] : S_small[n / d]) - pcnt;
            }
            for (int i = r; i >= q; --i) S_small[i] -= S_small[i / p] - pcnt;
        }
    }

    // Valid ONLY for x <= sqrt(n) or x = floor(n / k)
    int get(int x) const {
        if (x < 2) return 0;
        if (x <= r) return S_small[x];
        return S_large[n / x];
    }

    int pi() const { return get(n); }           // primes <= n
    int quot(int k) const { return get(n / k); } // primes <= n / k, k >= 1

    // numbers p * q <= n with primes p <= q   (4, 6, 9, 10, ...)
    int semiprimes() const {
        int res = 0;
        for (int i = 0; i < (int)primes.size(); ++i) res += quot(primes[i]) - i;
        return res;
    }

    // numbers p * q <= n with primes p < q    (6, 10, 14, 15, ...)
    int distinct_semiprimes() const { return semiprimes() - (int)primes.size(); }

    // numbers <= n with exactly 4 divisors: p * q or p^3   (CF 665F)
    int four_divisors() const { return distinct_semiprimes() + get(icbrt(n)); }
};

// all primes in [L, R]; memory O(R - L + sqrt(R))
vector<int> primes_in_range(int L, int R) {
    L = max(L, 2LL);
    vector<int> res;
    if (L > R) return res;
    int lim = isqrt(R);
    vector<bool> comp(lim + 1);
    vector<char> good(R - L + 1, 1);
    for (int i = 2; i <= lim; ++i) {
        if (comp[i]) continue;
        for (int j = i * i; j <= lim; j += i) comp[j] = true;
        for (int j = max(i * i, (L + i - 1) / i * i); j <= R; j += i) good[j - L] = 0;
    }
    for (int v = L; v <= R; ++v)
        if (good[v - L]) res.push_back(v);
    return res;
}

// number of primes in [L, R], for any L and R
int count_in_range(int L, int R) {
    if (L > R) return 0;
    return PrimeCount(R).pi() - PrimeCount(L - 1).pi();
}

// k-th prime, k >= 1 (nth_prime(1) = 2)
int nth_prime(int k) {
    int x = 1;
    if (k >= 1000) {
        double a = log((double)k), b = log(a);
        x = k * (a + b - 1 + (b - 2) / a);
    }
    int c = PrimeCount(x).pi();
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

// Miller-Rabin, exact for every 64-bit x
bool is_prime(int x) {
    if (x < 2) return false;
    const int bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int p : bases)
        if (x % p == 0) return x == p;
    int d = x - 1, s = 0;
    while (d % 2 == 0) d /= 2, ++s;
    auto mul = [&](int a, int b) { return (int)((__int128)a * b % x); };
    for (int a : bases) {
        int y = 1, base = a;
        for (int e = d; e; e >>= 1) {
            if (e & 1) y = mul(y, base);
            base = mul(base, base);
        }
        if (y == 1 || y == x - 1) continue;
        bool composite = true;
        for (int i = 1; i < s && composite; ++i) {
            y = mul(y, y);
            if (y == x - 1) composite = false;
        }
        if (composite) return false;
    }
    return true;
}

int next_prime(int x) {                         // smallest prime > x
    for (++x; !is_prime(x); ++x) {}
    return x;
}

int prev_prime(int x) {                         // largest prime < x, or -1
    for (--x; x >= 2; --x)
        if (is_prime(x)) return x;
    return -1;
}

// sum of primes <= n. Exact while the result fits in 64 bits (n <= 10^10)
int prime_sum(int n) {
    if (n < 2) return 0;
    int r = isqrt(n);
    auto total = [](int v) { return (int)((__int128)v * (v + 1) / 2 - 1); };
    vector<int> small(r + 1), large(r + 1);
    for (int i = 1; i <= r; ++i) small[i] = total(i), large[i] = total(n / i);
    for (int p = 2; p <= r; ++p) {
        if (small[p] == small[p - 1]) continue;
        int before = small[p - 1], q = p * p;
        for (int i = 1; i <= min(r, n / q); ++i) {
            int d = i * p;
            large[i] -= p * ((d <= r ? large[d] : small[n / d]) - before);
        }
        for (int i = r; i >= q; --i) small[i] -= p * (small[i / p] - before);
    }
    return large[1];
}

void solve() {
    int n;
    cin >> n;
    PrimeCount pc(n);
    cout << "pi(n)          = " << pc.pi() << endl;
    cout << "semiprimes     = " << pc.semiprimes() << endl;
    cout << "four divisors  = " << pc.four_divisors() << endl;
    cout << "n-th prime     = " << nth_prime(n) << endl;
    cout << "next prime     = " << next_prime(n) << endl;
    cout << "sum of primes  = " << prime_sum(n) << endl;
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