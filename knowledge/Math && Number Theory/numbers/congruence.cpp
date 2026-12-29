#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

/*
    NOTE: Congruence
    a ≡ b (mod n)
    a = b + q * n
*/

/*
    NOTE: Congruence properties
    ax ≡ ay (mod n), gcd(a, n) = d
    then x ≡ y (mod n/d)
*/

/*
    NOTE: NOTES
    // if p :=> (x + y) ^ p ≡ x ^ p + y ^ p (mod p)

    NOTE: ==========
    a ≡ b (mod n), c ≡ d (mod n)
    then:
    a + c ≡ b + d (mod n)
    a * c ≡ b * d (mod n)
    a - c ≡ b - d (mod n)
*/


/*
    NOTE: Linear Modular Equation
    ax ≡ b (mod n)
    Let g = gcd(a, n)
*/

int extended_gcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int x1, y1;
    int g = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// all x in [0, n-1] with ax ≡ b (mod n), n > 0
vector<int> modular_equation(int a, int b, int n) {
    a = (a % n + n) % n;
    b = (b % n + n) % n;
    int x, y;
    int g = extended_gcd(a, n, x, y);
    if (b % g) return {};
    int step = n / g;
    int x0 = (__int128)((x % step + step) % step) * (b / g) % step;
    vector<int> ans(g);
    for (int i = 0; i < g; ++i) ans[i] = x0 + i * step;
    return ans;
}