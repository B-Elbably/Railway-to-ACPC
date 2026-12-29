#ifndef CP_TEMPLATE_LIBRARY_ONLY
#define CP_TEMPLATE_LIBRARY_ONLY
#define EXACT_MATCH_OWNS_FFT_GUARD
#endif
#include "fft.cpp"
#ifdef EXACT_MATCH_OWNS_FFT_GUARD
#undef CP_TEMPLATE_LIBRARY_ONLY
#undef EXACT_MATCH_OWNS_FFT_GUARD
#endif

/*
    Exact lowercase-string matching via weighted complex correlation.
    A matching character pair contributes 1; any mismatch loses at least
    1 - cos(2*pi/26) from the real coefficient.
    Complexity: O(N log N); memory: O(N), with one spectrum freed before inversion.
    Iterative FFT butterflies give cache-local passes without recursive allocations.
    Dependencies: fft.cpp (included above; copy it with this template).
    Usage: read text and pattern; print zero-based matching positions.
*/
namespace weighted_exact_match {

vector<int> find_matches(const string& text, const string& pattern) {
    const size_t n = text.size(), m = pattern.size();
    if (m == 0) {
        vector<int> positions(n + 1);
        iota(positions.begin(), positions.end(), 0);
        return positions;
    }
    if (m > n) return {};

    const size_t need = n + m - 1;
    size_t length = 1;
    while (length < need) length <<= 1;

    const double pi = acos(-1.0);
    array<fft::cd, 26> letter;
    for (int c = 0; c < 26; ++c) {
        const double angle = 2.0 * pi * c / 26.0;
        letter[c] = fft::cd(cos(angle), sin(angle));
    }

    vector<fft::cd> text_fft(length), pattern_fft(length);
    for (size_t i = 0; i < n; ++i) {
        text_fft[i] = letter[text[i] - 'a'];
    }
    for (size_t i = 0; i < m; ++i) {
        pattern_fft[m - 1 - i] = conj(letter[pattern[i] - 'a']);
    }

    fft::transform(text_fft, false);
    fft::transform(pattern_fft, false);
    for (size_t i = 0; i < length; ++i) text_fft[i] *= pattern_fft[i];
    vector<fft::cd>().swap(pattern_fft);
    fft::transform(text_fft, true);

    // A one-letter mismatch reduces the real sum by at least 1-cos(2*pi/26) > 0.01.
    const double threshold = static_cast<double>(m) - 0.01;
    vector<int> positions;
    for (size_t start = 0; start + m <= n; ++start) {
        if (text_fft[start + m - 1].real() > threshold) {
            positions.push_back(static_cast<int>(start));
        }
    }
    return positions;
}

}  // namespace weighted_exact_match

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    string text, pattern;
    cin >> text >> pattern;
    const vector<int> positions = weighted_exact_match::find_matches(text, pattern);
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
