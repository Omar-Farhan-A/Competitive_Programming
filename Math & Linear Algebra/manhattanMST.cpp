/*
 Generates O(n) candidate edges containing a Manhattan MST.
 Edge format: {weight, u, v}, 0-based indexing.
 Run Kruskal on the returned edges to obtain the MST.
 Time: O(n log n), Space: O(n).
 */
using pll = pair<ll, ll>;
using Edge = array<ll, 3>; // {weight, u, v}
vector<Edge> manhattanMST(vector<pll> p) {
    int n = p.size();
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    vector<Edge> edges;
    for (int k = 0; k < 4; k++) {
        sort(id.begin(), id.end(), [&](int i, int j) {
            return p[i].first + p[i].second <
                   p[j].first + p[j].second;
        });
        map<ll, int> sweep;
        for (int i: id) {
            auto [x, y] = p[i];
            for (auto it = sweep.lower_bound(-y);
                 it != sweep.end();) {
                int j = it->second;
                ll dx = x - p[j].first;
                ll dy = y - p[j].second;
                if (dy > dx) break;
                edges.push_back({dx + dy, i, j});
                it = sweep.erase(it);
            }
            sweep[-y] = i;
        }
        for (auto &[x, y]: p) {
            if (k & 1) x = -x;
            else swap(x, y);
        }
    }
    return edges;
}
