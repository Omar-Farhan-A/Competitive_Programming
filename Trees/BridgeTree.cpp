// ============================================================================
//  BRIDGE TREE   (2-edge-connected components)   iterative, nodes 1..n
// ----------------------------------------------------------------------------
//  A bridge is an edge whose removal disconnects the graph. Remove all bridges:
//  what is left are the 2-edge-connected components (inside one, every two
//  nodes have 2 paths with no common EDGE). Shrink each component to one node:
//  the bridges connect them into a TREE (a forest if the graph is disconnected).
//
//  BridgeTree g(n);      nodes 1..n
//  g.addEdge(u, v)       undirected. Multi-edges and self-loops are fine.
//  g.build()             call once after all edges.
//  g.comp[v]             component of node v, in 0..g.k-1
//  g.k                   number of components = number of tree nodes
//  g.tree                adjacency of the bridge tree (nodes 0..k-1)
//  g.isBridge[i]         is edge i a bridge (edges numbered 0.. in addEdge order)
//
//  WHEN TO USE
//      - "Which roads are critical / necessary?"  -> isBridge.
//      - "Can u reach v after removing ANY one edge?" -> comp[u] == comp[v].
//      - "Number of edges that MUST be passed from u to v"
//          -> distance between comp[u] and comp[v] in the tree.
//      - "Add one edge to make the graph 2-edge-connected" / "min edges to add"
//          -> (number of leaves of the tree + 1) / 2.
//      - Any question about bridges that becomes easy on a tree: build the tree,
//        then use your tree templates (diameter, LCA, DP) on g.tree.
//
//  EXAMPLE PROBLEM   (CF 1000E "We Need More Bosses")
//      Connected graph, n, m <= 3e5. Choose s, t to maximize the number of edges
//      that every s-t path must use. Those are the bridges on the path, so the
//      answer is the DIAMETER of the bridge tree.

//  COMPLEXITY   O(n + m)
// ============================================================================

struct BridgeTree {
    int n, m = 0, k = 0;
    vector<vector<pair<int, int>>> adj;
    vector<pair<int, int>> ed;
    vector<int> tin, low, comp;
    vector<bool> isBridge;
    vector<vector<int>> tree;

    BridgeTree(int n) : n(n), adj(n + 1) {}

    void addEdge(int u, int v) {
        adj[u].push_back({v, m});
        adj[v].push_back({u, m});
        ed.push_back({u, v});
        m++;
    }

    // finds bridges, components and the tree
    void build() {
        tin.assign(n + 1, -1); low.assign(n + 1, 0); isBridge.assign(m, false);
        vector<int> it(n + 1, 0), pe(n + 1, -1), st;
        int timer = 0;
        for (int r = 1; r <= n; r++) {
            if (tin[r] != -1) continue;
            st = {r};
            tin[r] = low[r] = timer++;
            while (!st.empty()) {
                int u = st.back();
                if (it[u] < sz(adj[u])) {
                    auto [v, id] = adj[u][it[u]++];
                    if (id == pe[u]) continue;
                    if (tin[v] == -1) {
                        pe[v] = id;
                        tin[v] = low[v] = timer++;
                        st.push_back(v);
                    } else low[u] = min(low[u], tin[v]);
                } else {
                    st.pop_back();
                    if (st.empty()) continue;
                    int p = st.back();
                    low[p] = min(low[p], low[u]);
                    if (low[u] > tin[p]) isBridge[pe[u]] = true;
                }
            }
        }
        comp.assign(n + 1, -1);
        for (int r = 1; r <= n; r++) {
            if (comp[r] != -1) continue;
            comp[r] = k;
            st = {r};
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (auto [v, id] : adj[u])
                    if (!isBridge[id] && comp[v] == -1) comp[v] = k, st.push_back(v);
            }
            k++;
        }
        tree.assign(k, {});
        for (int i = 0; i < m; i++) {
            if (!isBridge[i]) continue;
            int a = comp[ed[i].first], b = comp[ed[i].second];
            tree[a].push_back(b);
            tree[b].push_back(a);
        }
    }
};
