#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define endl '\n'

const int EPS = -1e9;
const int INF = 4e18;
const int MOD = 1e9 + 7;


struct Node {
    long long mn, mx;
    Node() : mn(INF), mx(-INF) {}
    Node(long long v) : mn(v), mx(v) {}
};

class SegmentTree {
private:
    int size;
    vector<Node> seg;

    Node merge(const Node &a, const Node &b) {
        Node res;
        res.mn = min(a.mn, b.mn);
        res.mx = max(a.mx, b.mx);
        return res;
    }

    void build(const vector<long long> &v, int x, int lx, int rx) {
        if (rx - lx == 1) {
            if (lx < (int)v.size())
                seg[x] = Node(v[lx]);
            return;
        }

        int mid = (lx + rx) >> 1;
        build(v, 2*x+1, lx, mid);
        build(v, 2*x+2, mid, rx);
        seg[x] = merge(seg[2*x+1], seg[2*x+2]);
    }

    void update(int x, int lx, int rx, int idx, long long v) {
        if (rx - lx == 1) {
            seg[x] = Node(v);
            return;
        }

        int mid = (lx + rx) >> 1;
        if (idx < mid)
            update(2*x+1, lx, mid, idx, v);
        else
            update(2*x+2, mid, rx, idx, v);

        seg[x] = merge(seg[2*x+1], seg[2*x+2]);
    }

    Node query(int x, int lx, int rx, int l, int r) {
        if (lx >= r || rx <= l) return Node(); // identity
        if (lx >= l && rx <= r) return seg[x];

        int mid = (lx + rx) >> 1;
        return merge(
            query(2*x+1, lx, mid, l, r),
            query(2*x+2, mid, rx, l, r)
        );
    }

public:
    SegmentTree(const vector<long long> &v) {
        size = 1;
        while (size < (int)v.size()) size <<= 1;
        seg.assign(2 * size, Node());
        build(v, 0, 0, size);
    }

    void update(int idx, long long v) {
        update(0, 0, size, idx, v);
    }

    Node query(int l, int r) {
        return query(0, 0, size, l, r);
    }

    int findPos(bool wantMin) const {
        int x = 0, lx = 0, rx = size;
        while (rx - lx > 1) {
            int mid = (lx + rx) >> 1;
            bool left = wantMin ? seg[2*x+1].mn == seg[x].mn
                                : seg[2*x+1].mx == seg[x].mx;
            if (left) x = 2*x+1, rx = mid;
            else x = 2*x+2, lx = mid;
        }
        return lx;
    }
};

// [l, r) 0-indexed

void solve() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    SegmentTree st(a);
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int i, v;
            cin >> i >> v;
            --i;
            a[i] = v;
            st.update(i, v);
        }else {
            int x;
            cin >> x;
            if (st.query(0, n).mn > x || st.query(0, n).mx < x) {
                cout << -1 << endl;
                continue;
            }
            int l = st.findPos(true);
            int r = st.findPos(false);
            while (abs(l - r) > 1) {
                int mid = (l + r) >> 1;
                if (a[mid] <= x) l = mid;
                else r = mid;
            }
            cout << min(l, r) + 1 << endl;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // #ifndef ONLINE_JUDGE
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    // #endif
    int t = 1;
    cin >> t;
    while (t--) solve();
}