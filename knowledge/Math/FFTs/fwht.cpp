#include <bits/stdc++.h>
using namespace std;

#ifndef CP_COMMON_MACROS
#define CP_COMMON_MACROS
#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'
#endif

/*
    Raw and modular OR, AND, and XOR convolution.
    Assumptions: arrays are zero-padded to a power of two; modular XOR requires gcd(N, mod) = 1.
    Complexity: O(N log N); memory: O(N), with in-place butterfly transforms.
    Iterative butterflies are cache-friendly and need no recursion or per-level allocation.
    Dependencies: None (standalone).
    Usage: call fwht::raw_convolution or fwht::mod_convolution with an operation.
*/
namespace fwht {
enum class Operation { OR, AND, XOR };

size_t padded_size(size_t a, size_t b) {
    size_t n = 1;
    while (n < max(a, b)) n <<= 1;
    return n;
}

void transform_raw(vector<int>& a, Operation op, bool inverse) {
    const size_t n = a.size();
    for (size_t len = 1; len < n; len <<= 1) {
        for (size_t start = 0; start < n; start += 2 * len) {
            for (size_t j = 0; j < len; ++j) {
                int& left = a[start + j];
                int& right = a[start + j + len];
                if (op == Operation::OR) {
                    if (inverse) right -= left;
                    else right += left;
                } else if (op == Operation::AND) {
                    if (inverse) left -= right;
                    else left += right;
                } else {
                    const int u = left, v = right;
                    left = u + v;
                    right = u - v;
                }
            }
        }
    }

    if (inverse && op == Operation::XOR) {
        // The XOR transform is self-inverse up to a factor of N.
        for (int& value : a) value /= static_cast<int>(n);
    }
}

int normalize(int value, int mod) {
    value %= mod;
    if (value < 0) value += mod;
    return value;
}

int add_mod(int a, int b, int mod) {
    return static_cast<int>((static_cast<__int128>(a) + b) % mod);
}

int sub_mod(int a, int b, int mod) {
    __int128 value = static_cast<__int128>(a) - b;
    value %= mod;
    if (value < 0) value += mod;
    return static_cast<int>(value);
}

int mul_mod(int a, int b, int mod) {
    return static_cast<int>(static_cast<__int128>(a) * b % mod);
}

int inverse_mod(int a, int mod) {
    if (mod == 1) return 0;
    __int128 old_r = a, r = mod, old_x = 1, x = 0;
    while (r) {
        const __int128 q = old_r / r;
        const __int128 next_r = old_r - q * r;
        const __int128 next_x = old_x - q * x;
        old_r = r;
        r = next_r;
        old_x = x;
        x = next_x;
    }
    if (old_r != 1) throw invalid_argument("XOR inverse needs gcd(N, mod) = 1");
    old_x %= mod;
    if (old_x < 0) old_x += mod;
    return static_cast<int>(old_x);
}

void transform_mod(vector<int>& a, Operation op, bool inverse, int mod) {
    const size_t n = a.size();
    for (size_t len = 1; len < n; len <<= 1) {
        for (size_t start = 0; start < n; start += 2 * len) {
            for (size_t j = 0; j < len; ++j) {
                int& left = a[start + j];
                int& right = a[start + j + len];
                if (op == Operation::OR) {
                    right = inverse ? sub_mod(right, left, mod) : add_mod(right, left, mod);
                } else if (op == Operation::AND) {
                    left = inverse ? sub_mod(left, right, mod) : add_mod(left, right, mod);
                } else {
                    const int u = left, v = right;
                    left = add_mod(u, v, mod);
                    right = sub_mod(u, v, mod);
                }
            }
        }
    }

    if (inverse && op == Operation::XOR) {
        const int inv_n = inverse_mod(static_cast<int>(n % mod), mod);
        for (int& value : a) value = mul_mod(value, inv_n, mod);
    }
}

vector<int> raw_convolution(const vector<int>& a, const vector<int>& b, Operation op) {
    if (a.empty() || b.empty()) return {};
    const size_t n = padded_size(a.size(), b.size());
    vector<int> x(n), y(n);
    copy(all(a), x.begin());
    copy(all(b), y.begin());

    transform_raw(x, op, false);
    transform_raw(y, op, false);
    for (size_t i = 0; i < n; ++i) x[i] *= y[i];
    transform_raw(x, op, true);
    return x;
}

vector<int> mod_convolution(const vector<int>& a, const vector<int>& b, Operation op, int mod) {
    if (mod <= 0) throw invalid_argument("mod must be positive");
    if (a.empty() || b.empty()) return {};
    const size_t n = padded_size(a.size(), b.size());
    vector<int> x(n), y(n);
    for (size_t i = 0; i < a.size(); ++i) x[i] = normalize(a[i], mod);
    for (size_t i = 0; i < b.size(); ++i) y[i] = normalize(b[i], mod);

    transform_mod(x, op, false, mod);
    transform_mod(y, op, false, mod);
    for (size_t i = 0; i < n; ++i) x[i] = mul_mod(x[i], y[i], mod);
    transform_mod(x, op, true, mod);
    return x;
}
}  // namespace fwht

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    int n, m, modular_mode;
    string type;
    cin >> n >> m >> type >> modular_mode;

    fwht::Operation op;
    if (type == "OR") op = fwht::Operation::OR;
    else if (type == "AND") op = fwht::Operation::AND;
    else if (type == "XOR") op = fwht::Operation::XOR;
    else throw invalid_argument("operation must be OR, AND, or XOR");

    int mod = 0;
    if (modular_mode) cin >> mod;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    const vector<int> result = modular_mode
        ? fwht::mod_convolution(a, b, op, mod)
        : fwht::raw_convolution(a, b, op);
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
