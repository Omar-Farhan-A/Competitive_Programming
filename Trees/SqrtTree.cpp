struct SqrtTree {
    using T = long long;
    static constexpr T ID = 0; // Identity (0,LLmax,LLmin)
    int n, SQ;
    vector<int> dep, par, up;
    vector<T> a, block;
    vector<vector<int> > adj;

    SqrtTree(int n) : n(n) {
        SQ = max(1, (int) sqrt(n));
        dep.resize(n + 1);
        par.resize(n + 1);
        up.resize(n + 1);
        a.resize(n + 1, ID);
        block.resize(n + 1, ID);
        adj.resize(n + 1);
    }

    T merge(T x, T y) {
        return x + y;
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int u, int p) {
        par[u] = p;
        if (dep[u] % SQ == 0) {
            up[u] = p;
            block[u] = a[u];
        } else {
            up[u] = up[p];
            block[u] = merge(a[u], block[p]);
        }
        for (int v: adj[u]) {
            if (v == p) continue;
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
    }

    void build(int root = 1) {
        dep[root] = 0;
        dfs(root, root);
    }

    int lca(int u, int v) {
        while (up[u] != up[v]) {
            if (dep[u] < dep[v]) swap(u, v);
            u = up[u];
        }
        if (dep[u] < dep[v]) swap(u, v);
        while (dep[u] > dep[v])
            u = par[u];
        while (u != v) {
            u = par[u];
            v = par[v];
        }
        return u;
    }

    int kthAncestor(int u, int k) {
        if (k < 0 || k > dep[u]) return -1;
        int d = dep[u] - k;
        while (dep[u] > d && dep[up[u]] >= d)
            u = up[u];
        while (dep[u] > d)
            u = par[u];
        return u;
    }

    int dist(int u, int v) {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }

    // Zero-based
    int kthOnPath(int u, int v, int k) {
        int l = lca(u, v);
        int d1 = dep[u] - dep[l];
        int d2 = dep[v] - dep[l];
        if (k < 0 || k > d1 + d2) return -1;
        if (k <= d1)
            return kthAncestor(u, k);
        return kthAncestor(v, d1 + d2 - k);
    }

    T query(int u, int v, bool edge = false) {
        T ans = ID;
        while (up[u] != up[v]) {
            if (dep[u] < dep[v]) swap(u, v);
            ans = merge(ans, block[u]);
            u = up[u];
        }
        if (dep[u] < dep[v]) swap(u, v);
        while (dep[u] > dep[v]) {
            ans = merge(ans, a[u]);
            u = par[u];
        }
        while (u != v) {
            ans = merge(ans, merge(a[u], a[v]));
            u = par[u];
            v = par[v];
        }
        return edge ? ans : merge(ans, a[u]);
    }
};
