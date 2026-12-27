#include <bits/stdc++.h>
using namespace std;

// Articulation Points + Block Cut Tree (1-indexed), O(n + m)
// Tree nodes: 1..n  = original vertices
//             n+1.. = blocks (biconnected components)
// Each block is connected to all of its vertices.
struct BlockCutTree {
    int n, timer = 0, blocks = 0;
    vector<vector<int>> adj, tree;
    vector<int> tin, low, st;
    vector<bool> is_cut;

    BlockCutTree(int n) : n(n), adj(n + 1), tree(2 * n + 1),
                          tin(n + 1), low(n + 1), is_cut(n + 1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, bool root) {
        tin[u] = low[u] = ++timer;
        st.push_back(u);
        int children = 0;
        for (int v : adj[u]) {
            if (tin[v]) {
                low[u] = min(low[u], tin[v]);
                continue;
            }
            dfs(v, false);
            low[u] = min(low[u], low[v]);
            if (low[v] >= tin[u]) {          // new block with head u
                children++;
                if (!root || children > 1) is_cut[u] = true;
                int b = n + (++blocks);
                int x;
                do {
                    x = st.back(); st.pop_back();
                    tree[b].push_back(x);
                    tree[x].push_back(b);
                } while (x != v);
                tree[b].push_back(u);
                tree[u].push_back(b);
            }
        }
    }

    void build() {
        for (int i = 1; i <= n; i++) {
            if (tin[i]) continue;
            if (adj[i].empty()) {            // isolated vertex = own block
                tin[i] = ++timer;
                int b = n + (++blocks);
                tree[b].push_back(i);
                tree[i].push_back(b);
                continue;
            }
            st.clear();
            dfs(i, true);
        }
    }
};