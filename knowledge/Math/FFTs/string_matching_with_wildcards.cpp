#ifndef CP_TEMPLATE_LIBRARY_ONLY
#define CP_TEMPLATE_LIBRARY_ONLY
#define WILDCARD_OWNS_FFT_GUARD
#endif
#include "fft.cpp"
#ifdef WILDCARD_OWNS_FFT_GUARD
#undef CP_TEMPLATE_LIBRARY_ONLY
#undef WILDCARD_OWNS_FFT_GUARD
#endif

/*
    Finds pattern occurrences where '?' matches any one byte.
    Assumptions: FFT rounding is exact for the sum of squared byte differences.
    Complexity: O(N log N) using two convolutions; memory: O(N).
    Iterative FFT butterflies avoid recursion and keep each pass contiguous.
    Dependencies: fft.cpp (included above; copy it with this template).
    Usage: read text and pattern; print zero-based matching positions.
*/
namespace wildcard_matching {

vector<int> find_matches(const string& text, const string& pattern, char wildcard = '?') {
    const size_t n = text.size(), m = pattern.size();
    if (m == 0) {
        vector<int> positions(n + 1);
        iota(positions.begin(), positions.end(), 0);
        return positions;
    }
    if (m > n) return {};

    vector<int> text_value(n), text_square(n);
    vector<int> pattern_value(m), pattern_mask(m);
    for (size_t i = 0; i < n; ++i) {
        text_value[i] = static_cast<unsigned char>(text[i]);
        text_square[i] = text_value[i] * text_value[i];
    }

    int pattern_square_sum = 0;
    for (size_t i = 0; i < m; ++i) {
        const bool ignored = pattern[i] == wildcard;
        const size_t reversed = m - 1 - i;
        pattern_mask[reversed] = !ignored;
        if (!ignored) {
            pattern_value[reversed] = static_cast<unsigned char>(pattern[i]);
            pattern_square_sum += pattern_value[reversed] * pattern_value[reversed];
        }
    }

    // At each alignment, sum (text_byte - pattern_byte)^2 over non-wildcard positions.
    const vector<int> text_part = fft::convolution(text_square, pattern_mask);
    const vector<int> cross = fft::convolution(text_value, pattern_value);
    vector<int> positions;
    for (size_t start = 0; start + m <= n; ++start) {
        const size_t at = start + m - 1;
        const int mismatch = text_part[at] - 2 * cross[at] + pattern_square_sum;
        if (mismatch == 0) positions.push_back(start);
    }
    return positions;
}
}  // namespace wildcard_matching

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    string text, pattern;
    cin >> text >> pattern;
    const vector<int> positions = wildcard_matching::find_matches(text, pattern);
    cout << positions.size() << endl;
    for (int position : positions) cout << position << ' ';
    cout << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
#endif
