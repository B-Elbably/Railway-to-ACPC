#ifndef CP_FFT_CPP_INCLUDED
#define CP_FFT_CPP_INCLUDED

#include <bits/stdc++.h>
using namespace std;

#ifndef CP_COMMON_MACROS
#define CP_COMMON_MACROS
#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'
#endif

/*
    Real-valued FFT convolution, rounded to integer coefficients.
    Assumptions: power-of-two padding; coefficients and input size stay within double precision bounds.
    Complexity: O(N log N); memory: O(N), with one spectrum freed before the inverse pass.
    Iterative butterflies improve locality and avoid recursion overhead.
    Dependencies: None (standalone).
    Usage: read n, m and both coefficient arrays; print fft::convolution(a, b).
*/
namespace fft {
using cd = complex<double>;

void transform(vector<cd>& a, bool inverse) {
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

    const double pi = acos(-1.0);
    for (size_t len = 2; len <= n; len <<= 1) {
        const double angle = 2.0 * pi / len * (inverse ? -1.0 : 1.0);
        const cd step(cos(angle), sin(angle));
        for (size_t start = 0; start < n; start += len) {
            cd root(1.0, 0.0);
            for (size_t offset = 0; offset < len / 2; ++offset) {
                const cd even = a[start + offset];
                const cd odd = a[start + offset + len / 2] * root;
                a[start + offset] = even + odd;
                a[start + offset + len / 2] = even - odd;
                root *= step;
            }
        }
        if (len == n) break;
    }

    if (inverse) {
        for (cd& value : a) value /= static_cast<double>(n);
    }
}

vector<int> convolution(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return {};

    const size_t result_size = a.size() + b.size() - 1;
    size_t n = 1;
    while (n < result_size) n <<= 1;

    vector<cd> fa(n), fb(n);
    for (size_t i = 0; i < a.size(); ++i) fa[i] = static_cast<double>(a[i]);
    for (size_t i = 0; i < b.size(); ++i) fb[i] = static_cast<double>(b[i]);

    transform(fa, false);
    transform(fb, false);
    for (size_t i = 0; i < n; ++i) fa[i] *= fb[i];
    vector<cd>().swap(fb);
    transform(fa, true);

    vector<int> result(result_size);
    for (size_t i = 0; i < result_size; ++i) {
        result[i] = llround(fa[i].real());
    }
    return result;
}
}  // namespace fft

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;

    const vector<int> result = fft::convolution(a, b);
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

#endif
