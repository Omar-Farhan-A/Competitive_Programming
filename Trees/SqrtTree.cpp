struct TreeBlocks {
    using T = long long;
    static constexpr T ID = 0;
    int n, B;
    vector<int> par, dep, h, top, kpar;
    vector<bool> isKey;
    vector<vector<int> > adj, belong;
    vector<T> a, block;

    TreeBlocks(int n, int B = 0) : n(n) {
        this->B = B ? B : max(1, (int) sqrt(n));
        par.resize(n + 1);
        dep.resize(n + 1);
        h.resize(n + 1);
        top.resize(n + 1);
        kpar.resize(n + 1);
        isKey.resize(n + 1);
        adj.resize(n + 1);
        belong.resize(n + 1);
        a.resize(n + 1, ID);
        block.resize(n + 1, ID);
    }

    T merge(T x, T y) {
        return x + y;
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs1(int u, int p) {
        par[u] = p;
        h[u] = 0;
        for (int v: adj[u]) {
            if (v == p) continue;
            dep[v] = dep[u] + 1;
            dfs1(v, u);
            h[u] = max(h[u], h[v] + 1);
        }
    }

    void dfs2(int u, int p) {
        isKey[u] = (p == 0) || (dep[u] % B == 0 && h[u] >= B);
        kpar[u] = top[p];
        top[u] = isKey[u] ? u : top[p];
        for (int v: adj[u]) {
            if (v == p) continue;
            dfs2(v, u);
        }
    }

    vector<int> getBlock(int u) {
        vector<int> nodes;
        if (!isKey[u]) return nodes;
        for (int v = u; v != kpar[u]; v = par[v])
            nodes.push_back(v);
        return nodes;
    }

    void build(int root = 1) {
        dep[root] = 0;
        dfs1(root, 0);
        dfs2(root, 0);
        for (int u = 1; u <= n; u++) {
            belong[u].clear();
            block[u] = ID;
        }
        for (int u = 1; u <= n; u++) {
            if (!isKey[u]) continue;
            for (int v: getBlock(u)) {
                belong[v].push_back(u);
                block[u] = merge(block[u], a[v]);
            }
        }
    }

    // Point Update: a[u] = val
    void update(int u, T val) {
        T diff = val - a[u];
        for (int b: belong[u])
            block[b] += diff;
        a[u] = val;
    }

    // Process path u -> l, excluding l.
    // l must be an ancestor of u.
    template<class F, class G>
    void climb(int u, int l, F one, G jump) {
        while (u != l) {
            if (isKey[u] && kpar[u] &&
                dep[kpar[u]] >= dep[l]) {
                jump(u);
                u = kpar[u];
            } else {
                one(u);
                u = par[u];
            }
        }
    }

    // l = LCA(u, v)
    T query(int u, int v, int l, bool edge = false) {
        T ans = ID;
        auto one = [&](int x) {
            ans = merge(ans, a[x]);
        };
        auto jump = [&](int x) {
            ans = merge(ans, block[x]);
        };
        climb(u, l, one, jump);
        climb(v, l, one, jump);
        return edge ? ans : merge(ans, a[l]);
    }
};
