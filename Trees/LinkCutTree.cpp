struct Tag {
    ll add = 0, set = 0;
    bool hasSet = false;
    bool empty() { return !add && !hasSet; }
    void merge(const Tag &b) {
        if (b.hasSet) *this = b;
        else add += b.add;
    }
};

struct Info {
    ll sum = 0, mx = LLONG_MIN, mn = LLONG_MAX;
    int len = 0;
    Info() {}
    Info(ll x) : sum(x), mx(x), mn(x), len(1) {}
    static Info merge(Info a, const Info &b) {
        a.sum += b.sum;
        a.mx = max(a.mx, b.mx);
        a.mn = min(a.mn, b.mn);
        a.len += b.len;
        return a;
    }
    void reverse() {}
    void apply(const Tag &t) {
        if (!len) return;
        if (t.hasSet) sum = t.set * len, mx = mn = t.set;
        sum += t.add * len, mx += t.add, mn += t.add;
    }
};

template<class Info, bool Lazy = false>
struct LinkCutTree {
private:
    struct Empty {};
    struct Node : conditional_t<Lazy, Tag, Empty> {
        Info val, agg;
        int c[2]{}, p = 0, sz = 1, vir = 0, tot = 1;
        bool rev = false;
    };
    vector<Node> t;
    vector<int> st;

    bool isRoot(int x) {
        int p = t[x].p;
        return !p || (t[p].c[0] != x && t[p].c[1] != x);
    }
    void pull(int x) {
        auto &a = t[x], &l = t[a.c[0]], &r = t[a.c[1]];
        a.sz = l.sz + r.sz + 1;
        a.tot = l.tot + r.tot + a.vir + 1;
        a.agg = Info::merge(Info::merge(l.agg, a.val), r.agg);
    }
    void rev(int x) {
        if (!x) return;
        swap(t[x].c[0], t[x].c[1]);
        t[x].agg.reverse();
        t[x].rev ^= 1;
    }
    void apply(int x, const Tag &tag) {
        if constexpr (Lazy) {
            if (!x) return;
            t[x].val.apply(tag), t[x].agg.apply(tag);
            static_cast<Tag&>(t[x]).merge(tag);
        }
    }
    void push(int x) {
        auto &a = t[x];
        if (a.rev)
            rev(a.c[0]), rev(a.c[1]), a.rev = false;
        if constexpr (Lazy) {
            auto &tag = static_cast<Tag&>(a);
            if (!tag.empty())
                apply(a.c[0], tag), apply(a.c[1], tag), tag = Tag();
        }
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p;
        int d = t[y].c[1] == x, b = t[x].c[d ^ 1];
        if (!isRoot(y)) t[z].c[t[z].c[1] == y] = x;
        t[x].p = z;
        t[x].c[d ^ 1] = y, t[y].p = x;
        t[y].c[d] = b;
        if (b) t[b].p = y;
        pull(y), pull(x);
    }
    void splay(int x) {
        st.clear(), st.push_back(x);
        for (int y = x; !isRoot(y);)
            st.push_back(y = t[y].p);
        while (!st.empty())
            push(st.back()), st.pop_back();
        while (!isRoot(x)) {
            int y = t[x].p, z = t[y].p;
            if (!isRoot(y))
                rotate((t[y].c[0] == x) == (t[z].c[0] == y) ? y : x);
            rotate(x);
        }
    }
    int access(int x) {
        int last = 0;
        for (int y = x; y; y = t[y].p) {
            splay(y);
            t[y].vir += t[t[y].c[1]].tot - t[last].tot;
            t[y].c[1] = last;
            if (last) t[last].p = y;
            pull(y), last = y;
        }
        splay(x);
        return last;
    }
    void split(int u, int v) { makeRoot(u), access(v); }

public:
    LinkCutTree(int n, Info init = Info(0)) : t(n + 1) {
        st.reserve(n + 1);
        t[0].sz = t[0].tot = 0;
        for (int i = 1; i <= n; i++) t[i].val = t[i].agg = init;
    }
    void makeRoot(int x) { access(x), rev(x); }
    int findRoot(int x) {
        access(x), push(x);
        while (t[x].c[0]) x = t[x].c[0], push(x);
        splay(x);
        return x;
    }
    bool connected(int u, int v) {
        if (u == v) return true;
        int a = findRoot(u);
        return a == findRoot(v);
    }
    bool link(int u, int v, bool check = true) {
        makeRoot(u);
        if (check && findRoot(v) == u) return false;
        access(v);
        t[u].p = v, t[v].vir += t[u].tot;
        pull(v);
        return true;
    }
    bool cut(int u, int v) {
        split(u, v);
        if (t[v].c[0] != u || t[u].c[1]) return false;
        t[v].c[0] = t[u].p = 0;
        pull(v);
        return true;
    }
    void setValue(int u, Info x) {
        access(u), t[u].val = x, pull(u);
    }
    Info getValue(int u) { access(u); return t[u].val; }
    Info query(int u, int v) { split(u, v); return t[v].agg; }
    Info queryFromRoot(int u) { access(u); return t[u].agg; }
    void pathUpdate(int u, int v, Tag tag) {
        static_assert(Lazy, "Enable Lazy");
        split(u, v), apply(v, tag);
    }
    void pathAdd(int u, int v, ll x) {
        pathUpdate(u, v, {x, 0, false});
    }
    void pathSet(int u, int v, ll x) {
        pathUpdate(u, v, {0, x, true});
    }
    int pathSize(int u, int v) { split(u, v); return t[v].sz; }
    int distance(int u, int v) { return pathSize(u, v) - 1; }
    int componentSize(int u) { makeRoot(u); return t[u].tot; }
    int subtreeSize(int root, int u) {
        split(root, u);
        return t[u].vir + 1;
    }
    int lca(int root, int u, int v) {
        makeRoot(root), access(u);
        return access(v);
    }
    int kthNode(int u, int v, int k) {
        split(u, v);
        if (k < 1 || k > t[v].sz) return 0;
        int x = v;
        while (true) {
            push(x);
            int l = t[x].c[0], s = t[l].sz;
            if (k <= s) x = l;
            else if (k == s + 1) { splay(x); return x; }
            else k -= s + 1, x = t[x].c[1];
        }
    }
};
