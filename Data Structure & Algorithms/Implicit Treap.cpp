mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

struct Treap {
    struct Node {
        ll val, sum, mx, mn;
        ll lazy = 0, lazySet = 0;
        int cnt = 1;
        bool rev = false, hasSet = false;
        uint64_t priority = rng();
        Node *left = nullptr, *right = nullptr;

        Node(ll x): val(x), sum(x), mx(x), mn(x) {
        }
    };

    using pnode = Node *;
    pnode root = nullptr;

    int size(pnode t) { return t ? t->cnt : 0; }
    ll sum(pnode t) { return t ? t->sum : 0; }
    ll mx(pnode t) { return t ? t->mx : LLONG_MIN; }
    ll mn(pnode t) { return t ? t->mn : LLONG_MAX; }

    void update(pnode t) {
        if (!t) return;
        t->cnt = 1 + size(t->left) + size(t->right);
        t->sum = t->val + sum(t->left) + sum(t->right);
        t->mx = max({t->val, mx(t->left), mx(t->right)});
        t->mn = min({t->val, mn(t->left), mn(t->right)});
    }

    void add(pnode t, ll x) {
        if (!t) return;
        t->val += x;
        t->sum += x * t->cnt;
        t->mx += x, t->mn += x;
        t->lazy += x;
    }

    void assign(pnode t, ll x) {
        if (!t) return;
        t->val = t->mx = t->mn = x;
        t->sum = x * t->cnt;
        t->hasSet = true;
        t->lazySet = x;
        t->lazy = 0;
    }

    void reverse(pnode t) {
        if (!t) return;
        swap(t->left, t->right);
        t->rev ^= 1;
    }

    void push(pnode t) {
        if (!t) return;
        if (t->rev) {
            reverse(t->left), reverse(t->right);
            t->rev = false;
        }
        if (t->hasSet) {
            assign(t->left, t->lazySet);
            assign(t->right, t->lazySet);
            t->hasSet = false;
        }
        if (t->lazy) {
            add(t->left, t->lazy);
            add(t->right, t->lazy);
            t->lazy = 0;
        }
    }

    // First k elements go to l
    void split(pnode t, int k, pnode &l, pnode &r) {
        if (!t) {
            l = r = nullptr;
            return;
        }
        push(t);
        if (size(t->left) < k) {
            split(t->right, k - size(t->left) - 1, t->right, r);
            l = t;
            update(l);
        } else {
            split(t->left, k, l, t->left);
            r = t;
            update(r);
        }
    }

    pnode merge(pnode a, pnode b) {
        if (!a) return b;
        if (!b) return a;
        if (a->priority > b->priority) {
            push(a);
            a->right = merge(a->right, b);
            update(a);
            return a;
        }
        push(b);
        b->left = merge(a, b->left);
        update(b);
        return b;
    }

    // Split into [0,l), [l,r], (r,n)
    void splitRange(int l, int r, pnode &a, pnode &b, pnode &c) {
        split(root, l, a, b);
        split(b, r - l + 1, b, c);
    }

    void insert(int pos, ll x) {
        pnode a, b;
        split(root, pos, a, b);
        root = merge(merge(a, new Node(x)), b);
    }

    void push_back(ll x) {
        root = merge(root, new Node(x));
    }

    void erase(int pos) {
        pnode a, b, c;
        splitRange(pos, pos, a, b, c);
        delete b;
        root = merge(a, c);
    }

    ll get(int pos) {
        pnode t = root;
        while (t) {
            push(t);
            int k = size(t->left);
            if (pos == k) return t->val;
            if (pos < k) t = t->left;
            else pos -= k + 1, t = t->right;
        }
        return -1;
    }

    void rangeAdd(int l, int r, ll x) {
        pnode a, b, c;
        splitRange(l, r, a, b, c);
        add(b, x);
        root = merge(a, merge(b, c));
    }

    void rangeSet(int l, int r, ll x) {
        pnode a, b, c;
        splitRange(l, r, a, b, c);
        assign(b, x);
        root = merge(a, merge(b, c));
    }

    void rangeReverse(int l, int r) {
        pnode a, b, c;
        splitRange(l, r, a, b, c);
        reverse(b);
        root = merge(a, merge(b, c));
    }

    void set(int pos, ll x) {
        rangeSet(pos, pos, x);
    }

    // Returns {sum, max, min}
    array<ll, 3> query(int l, int r) {
        pnode a, b, c;
        splitRange(l, r, a, b, c);
        array<ll, 3> ans = {sum(b), mx(b), mn(b)};
        root = merge(a, merge(b, c));
        return ans;
    }

    int size() { return size(root); }
};
