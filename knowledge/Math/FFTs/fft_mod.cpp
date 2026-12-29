#include <bits/stdc++.h>
using namespace std;

#ifndef CP_COMMON_MACROS
#define CP_COMMON_MACROS
#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'
#endif

/*
    Exact convolution modulo any target mod in [1, 1e9+7].
    Uses three NTT primes and CRT; shared transform length is at most 2^21,
    and min(|a|,|b|)*(mod-1)^2 must be below the CRT product.
    Complexity: O(N log N) with three prime convolutions; memory: O(N), with 32-bit NTT buffers.
    Iterative NTT butterflies beat recursive transforms in locality and stack usage.
    This is chosen over split FFT/MTT for exact results without floating-point rounding risk.
    Dependencies: None (standalone).
    Usage: read n, m, mod and both arrays; print convolution_mod(a, b, mod).
*/
namespace arbitrary_mod {

constexpr uint32_t P1 = 998244353, P2 = 1004535809, P3 = 469762049;
constexpr uint32_t ROOT = 3;
constexpr size_t MAX_N = 1u << 21;

template<uint32_t MOD>
uint32_t power(uint32_t a, uint64_t e) {
    uint64_t result = 1;
    while (e) {
        if (e & 1) result = result * a % MOD;
        a = static_cast<uint32_t>(static_cast<uint64_t>(a) * a % MOD);
        e >>= 1;
    }
    return static_cast<uint32_t>(result);
}

template<uint32_t MOD>
void ntt(vector<uint32_t>& a, bool inverse) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; ++i) {
        size_t bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (size_t len = 2; len <= n; len <<= 1) {
        uint32_t root = power<MOD>(ROOT, (MOD - 1) / len);
        if (inverse) root = power<MOD>(root, MOD - 2);
        for (size_t start = 0; start < n; start += len) {
            uint32_t w = 1;
            for (size_t j = 0; j < len / 2; ++j) {
                const uint32_t u = a[start + j];
                const uint32_t v = static_cast<uint32_t>(
                    static_cast<uint64_t>(a[start + j + len / 2]) * w % MOD
                );
                const uint32_t sum = u + v;
                a[start + j] = sum >= MOD ? sum - MOD : sum;
                a[start + j + len / 2] = u >= v ? u - v : u + MOD - v;
                w = static_cast<uint32_t>(static_cast<uint64_t>(w) * root % MOD);
            }
        }
        if (len == n) break;
    }

    if (inverse) {
        const uint32_t inv_n = power<MOD>(static_cast<uint32_t>(n), MOD - 2);
        for (uint32_t& x : a) {
            x = static_cast<uint32_t>(static_cast<uint64_t>(x) * inv_n % MOD);
        }
    }
}

template<uint32_t MOD>
vector<uint32_t> convolution_prime(const vector<uint32_t>& a, const vector<uint32_t>& b) {
    size_t n = 1;
    while (n < a.size() + b.size() - 1) n <<= 1;
    vector<uint32_t> x(n), y(n);
    for (size_t i = 0; i < a.size(); ++i) x[i] = a[i] % MOD;
    for (size_t i = 0; i < b.size(); ++i) y[i] = b[i] % MOD;

    ntt<MOD>(x, false);
    ntt<MOD>(y, false);
    for (size_t i = 0; i < n; ++i) {
        x[i] = static_cast<uint32_t>(static_cast<uint64_t>(x[i]) * y[i] % MOD);
    }
    vector<uint32_t>().swap(y);
    ntt<MOD>(x, true);
    x.resize(a.size() + b.size() - 1);
    return x;
}

vector<int> convolution_mod(const vector<int>& a, const vector<int>& b, int mod) {
    if (mod <= 0 || mod > 1'000'000'007LL) {
        throw invalid_argument("target mod must be in [1, 1e9+7]");
    }
    if (a.empty() || b.empty()) return {};

    size_t n = 1;
    const size_t need = a.size() + b.size() - 1;
    while (n < need) n <<= 1;
    if (n > MAX_N) throw length_error("three-prime NTT supports result lengths up to 2^21");

    const __int128 prime_product = static_cast<__int128>(P1) * P2 * P3;
    const __int128 coefficient_bound =
        static_cast<__int128>(min(a.size(), b.size())) * (mod - 1) * (mod - 1);
    if (coefficient_bound >= prime_product) {
        throw length_error("coefficient bound exceeds the CRT reconstruction range");
    }

    vector<uint32_t> x(a.size()), y(b.size());
    for (size_t i = 0; i < a.size(); ++i) {
        int value = a[i] % mod;
        if (value < 0) value += mod;
        x[i] = static_cast<uint32_t>(value);
    }
    for (size_t i = 0; i < b.size(); ++i) {
        int value = b[i] % mod;
        if (value < 0) value += mod;
        y[i] = static_cast<uint32_t>(value);
    }

    const vector<uint32_t> r1 = convolution_prime<P1>(x, y);
    const vector<uint32_t> r2 = convolution_prime<P2>(x, y);
    const vector<uint32_t> r3 = convolution_prime<P3>(x, y);

    const uint32_t inv_p1_mod_p2 = power<P2>(P1 % P2, P2 - 2);
    const uint32_t p12_mod_p3 = static_cast<uint32_t>(
        static_cast<uint64_t>(P1 % P3) * (P2 % P3) % P3
    );
    const uint32_t inv_p12_mod_p3 = power<P3>(p12_mod_p3, P3 - 2);
    const __int128 p12 = static_cast<__int128>(P1) * P2;

    vector<int> result(need);
    for (size_t i = 0; i < need; ++i) {
        const uint64_t diff2 = (static_cast<uint64_t>(r2[i]) + P2 - r1[i] % P2) % P2;
        const uint64_t t1 = diff2 * inv_p1_mod_p2 % P2;
        const __int128 x12 = r1[i] + static_cast<__int128>(P1) * t1;
        const uint64_t x12_mod_p3 = static_cast<uint64_t>(x12 % P3);
        const uint64_t diff3 = (static_cast<uint64_t>(r3[i]) + P3 - x12_mod_p3) % P3;
        const uint64_t t2 = diff3 * inv_p12_mod_p3 % P3;
        const __int128 exact = x12 + p12 * t2;
        result[i] = static_cast<int>(exact % mod);
    }
    return result;
}
}  // namespace arbitrary_mod

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    int n, m, mod;
    cin >> n >> m >> mod;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    const vector<int> result = arbitrary_mod::convolution_mod(a, b, mod);
    for (int i = 0; i < static_cast<int>(result.size()); ++i) {
        cout << result[i] << (i + 1 == static_cast<int>(result.size()) ? '\n' : ' ');
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
#endif
