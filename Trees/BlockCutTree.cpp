struct BlockCut {
    int n;
    vector<vector<int> > adj, blocks, tree;
    vector<int> tin, low, id;
    vector<bool> isCut;
 
    BlockCut(int n) : n(n), adj(n + 1) {
    }
 
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
 
    // finds cut vertices, blocks and the tree
    // the tree is 0 based---------->>>>
    void build() {
        tin.assign(n + 1, -1);
        low.assign(n + 1, 0);
        isCut.assign(n + 1, false);
        vector<int> it(n + 1, 0), st, stk;
        int timer = 0;
        for (int r = 1; r <= n; r++) {
            if (tin[r] != -1) continue;
            if (adj[r].empty()) {
                blocks.push_back({r});
                continue;
            }
            int kids = 0;
            st = {r};
            stk = {r};
            tin[r] = low[r] = timer++;
            while (!st.empty()) {
                int u = st.back();
                if (it[u] < sz(adj[u])) {
                    int v = adj[u][it[u]++];
                    if (tin[v] == -1) {
                        tin[v] = low[v] = timer++;
                        st.push_back(v);
                        stk.push_back(v);
                    } else low[u] = min(low[u], tin[v]);
                    continue;
                }
                st.pop_back();
                if (st.empty()) break;
                int p = st.back();
                low[p] = min(low[p], low[u]);
                if (low[u] < tin[p]) continue;
                if (p != r) isCut[p] = true;
                else kids++;
                blocks.push_back({p});
                while (true) {
                    int x = stk.back();
                    stk.pop_back();
                    blocks.back().push_back(x);
                    if (x == u) break;
                }
            }
            if (kids > 1) isCut[r] = true;
        }
        int B = sz(blocks), cnt = B;
        id.assign(n + 1, -1);
        for (int v = 1; v <= n; v++) if (isCut[v]) id[v] = cnt++;
        tree.assign(cnt, {});
        for (int b = 0; b < B; b++)
            for (int v: blocks[b]) {
                if (!isCut[v]) {
                    id[v] = b;
                    continue;
                }
                tree[b].push_back(id[v]);
                tree[id[v]].push_back(b);
            }
    }
