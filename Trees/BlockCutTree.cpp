//  BLOCK-CUT TREE   (articulation points + biconnected components)   nodes 1..n
// ----------------------------------------------------------------------------
//  An articulation point (cut vertex) is a node whose removal disconnects the
//  graph. A block (biconnected component) is a maximal piece with no cut vertex
//  inside: every two nodes of a block lie on a common simple cycle (or the block
//  is a single edge). Blocks share only cut vertices.
//  Block-cut tree: one tree node per block + one tree node per cut vertex,
//  an edge (block, cut vertex) when the cut vertex belongs to the block.
//
//  BlockCut g(n);        nodes 1..n
//  g.addEdge(u, v)       undirected
//  g.build()             call once after all edges
//  g.isCut[v]            is v an articulation point
//  g.blocks[b]           the nodes of block b (a cut vertex is in several blocks)
//  g.id[v]               tree node of v: its own node if v is a cut vertex,
//                        else the (only) block that contains v
//  g.tree                adjacency of the tree. Nodes 0..B-1 are blocks
//                        (B = sz(g.blocks)), nodes B.. are cut vertices.
//
//  WHEN TO USE
//      - "Which cities are critical?"  -> isCut.
//      - "Can you go from a to b WITHOUT passing through c?"
//          NO  iff  a == c, b == c, or (c is a cut vertex and id[c] is on the
//          tree path between id[a] and id[b]).
//      - "Nodes that lie on EVERY a-b path" -> cut vertices on the tree path.
//      - Questions about simple paths / cycles through vertices: blocks.
//      - Edges of one block: an edge (u, v) is in the block that has both u, v.
//      - Only need 2-EDGE-connectivity (remove edges, not nodes)? Bridge tree.
//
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
