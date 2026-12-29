#ifndef CP_TEMPLATE_LIBRARY_ONLY
#define CP_TEMPLATE_LIBRARY_ONLY
#define POLY_POW_OWNS_FFTMOD_GUARD
#endif
#include "fft_mod.cpp"
#ifdef POLY_POW_OWNS_FFTMOD_GUARD
#undef CP_TEMPLATE_LIBRARY_ONLY
#undef POLY_POW_OWNS_FFTMOD_GUARD
#endif

/*
    Raises a polynomial to a non-negative integer exponent modulo mod.
    Coefficients are stored from low to high degree; no truncation is applied.
    Assumptions: mod is in [1, 1e9+7]; fft_mod.cpp's 2^21 length and CRT bounds apply.
    Complexity: O(L log(L + 1) * (1 + log(k + 1))); memory: O(L).
    L is the result length.
    Iterative binary exponentiation avoids recursion and skips unused final squarings.
    Dependencies: fft_mod.cpp (included above; copy it with this template).
    Usage: read n, k, mod and n coefficients; print polynomial::power(a, k, mod).
*/
namespace polynomial {

void trim(vector<int>& a) {
    while (a.size() > 1 && a.back() == 0) a.pop_back();
}

vector<int> power(vector<int> base, uint64_t exponent, int mod) {
    if (mod <= 0) throw invalid_argument("mod must be positive");
    for (int& coefficient : base) {
        coefficient %= mod;
        if (coefficient < 0) coefficient += mod;
    }
    if (base.empty()) base.push_back(0);
    trim(base);

    vector<int> result{1 % mod};
    while (exponent > 0) {
        if (exponent & 1) {
            result = arbitrary_mod::convolution_mod(result, base, mod);
            trim(result);
        }
        exponent >>= 1;
        if (exponent > 0) {
            base = arbitrary_mod::convolution_mod(base, base, mod);
            trim(base);
        }
    }
    return result;
}

}  // namespace polynomial

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    int n, mod;
    uint64_t exponent;
    cin >> n >> exponent >> mod;
    vector<int> coefficients(n);
    for (int& coefficient : coefficients) cin >> coefficient;

    const vector<int> result = polynomial::power(coefficients, exponent, mod);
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
