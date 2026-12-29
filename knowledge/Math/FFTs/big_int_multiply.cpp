#ifndef CP_TEMPLATE_LIBRARY_ONLY
#define CP_TEMPLATE_LIBRARY_ONLY
#define BIG_INT_OWNS_FFT_GUARD
#endif
#include "fft.cpp"
#ifdef BIG_INT_OWNS_FFT_GUARD
#undef CP_TEMPLATE_LIBRARY_ONLY
#undef BIG_INT_OWNS_FFT_GUARD
#endif

/*
    Signed decimal big-integer multiplication using FFT convolution.
    Assumptions: rounded FFT coefficients remain exact within double precision bounds.
    Complexity: O(N log N); memory: O(N) for the reused FFT helper.
    The iterative FFT is fast and stack-free; base-10^4 limbs keep coefficient growth controlled.
    Dependencies: fft.cpp (included above; copy it with this template).
    Usage: read two signed decimal strings; print their product.
*/
namespace big_integer {
constexpr int BASE = 10000;
constexpr int DIGITS_PER_LIMB = 4;

vector<int> parse(string value, bool& negative) {
    if (value.empty()) throw invalid_argument("empty integer");
    size_t pos = 0;
    negative = false;
    if (value[pos] == '+' || value[pos] == '-') {
        negative = value[pos] == '-';
        ++pos;
    }
    if (pos == value.size()) throw invalid_argument("integer has no digits");
    for (size_t i = pos; i < value.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(value[i]))) {
            throw invalid_argument("integer contains a non-digit");
        }
    }
    while (pos + 1 < value.size() && value[pos] == '0') ++pos;
    if (value[pos] == '0') {
        negative = false;
        return {0};
    }

    vector<int> limbs;
    for (size_t end = value.size(); end > pos;) {
        const size_t begin = end - pos > DIGITS_PER_LIMB ? end - DIGITS_PER_LIMB : pos;
        int limb = 0;
        for (size_t i = begin; i < end; ++i) limb = limb * 10 + value[i] - '0';
        limbs.push_back(limb);
        end = begin;
    }
    return limbs;
}

string multiply(const string& lhs, const string& rhs) {
    bool negative_a, negative_b;
    const vector<int> a = parse(lhs, negative_a);
    const vector<int> b = parse(rhs, negative_b);
    if ((a.size() == 1 && a[0] == 0) || (b.size() == 1 && b[0] == 0)) return "0";

    vector<int> product = fft::convolution(a, b);
    int carry = 0;
    for (int& coefficient : product) {
        const int current = coefficient + carry;
        coefficient = current % BASE;
        carry = current / BASE;
    }
    while (carry > 0) {
        product.push_back(carry % BASE);
        carry /= BASE;
    }
    while (product.size() > 1 && product.back() == 0) product.pop_back();

    string result = negative_a != negative_b ? "-" : "";
    result += to_string(product.back());
    for (size_t i = product.size() - 1; i > 0; --i) {
        string limb = to_string(product[i - 1]);
        result += string(DIGITS_PER_LIMB - limb.size(), '0') + limb;
    }
    return result;
}
}  // namespace big_integer

#ifndef CP_TEMPLATE_LIBRARY_ONLY
void solve() {
    string a, b;
    cin >> a >> b;
    cout << big_integer::multiply(a, b) << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
#endif
