#include <bits/stdc++.h>
using namespace std;

#ifndef CP_COMMON_MACROS
#define CP_COMMON_MACROS
#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'
#endif

/*
    Exact polynomial convolution modulo 998244353 (primitive root 3).
    Assumptions: transform length is a power of two and at most 2^23.
    Complexity: O(N log N); memory: O(N), using 32-bit transform buffers.
    Iterative butterflies give contiguous access and avoid recursive stack work.
    Dependencies: None (standalone).
    Usage: read n, m and both coefficient arrays; print ntt::convolution(a, b).
*/
namespace ntt {
constexpr uint32_t MOD = 998244353;
constexpr uint32_t ROOT = 3;
constexpr size_t MAX_N = 1u << 23;

uint32_t power(uint32_t a, uint64_t e) {
    uint64_t result = 1;
    while (e) {
        if (e & 1) result = result * a % MOD;
        a = static_cast<uint32_t>(static_cast<uint64_t>(a) * a % MOD);
        e >>= 1;
    }
    return static_cast<uint32_t>(result);
}

void transform(vector<uint32_t>& a, bool inverse) {
    const size_t n = a.size();
    if (n == 0 || (n & (n - 1)) || n > MAX_N) {
        throw invalid_argument("NTT length must be a power of two <= 2^23");
    }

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
        uint32_t root = power(ROOT, (MOD - 1) / len);
        if (inverse) root = power(root, MOD - 2);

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
        const uint32_t inv_n = power(static_cast<uint32_t>(n), MOD - 2);
        for (uint32_t& x : a) {
            x = static_cast<uint32_t>(static_cast<uint64_t>(x) * inv_n % MOD);
        }
    }
}

vector<int> convolution(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return {};
    const size_t need = a.size() + b.size() - 1;
    size_t n = 1;
    while (n < need) n <<= 1;
    if (n > MAX_N) throw length_error("NTT result exceeds the 2^23 length limit");

    vector<uint32_t> x(n), y(n);
    for (size_t i = 0; i < a.size(); ++i) {
        int value = a[i] % MOD;
        if (value < 0) value += MOD;
        x[i] = static_cast<uint32_t>(value);
    }
    for (size_t i = 0; i < b.size(); ++i) {
        int value = b[i] % MOD;
        if (value < 0) value += MOD;
        y[i] = static_cast<uint32_t>(value);
    }

    transform(x, false);
    transform(y, false);
    for (size_t i = 0; i < n; ++i) {
        x[i] = static_cast<uint32_t>(static_cast<uint64_t>(x[i]) * y[i] % MOD);
    }
    vector<uint32_t>().swap(y);
    transform(x, true);

    vector<int> result(need);
    for (size_t i = 0; i < need; ++i) result[i] = x[i];
    return result;
}
}  // namespace ntt

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    const vector<int> result = ntt::convolution(a, b);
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
