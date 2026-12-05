// BM(s): returns shortest linear recurrence coefficients.
// kth(s, k): returns s[k], 0-based.
// Requires prime mod, normalized values and 2*d terms.
// Time: O(n^2 + d^2 log k), d = recurrence order.
const int mod = 1e9 + 7;

ll power(ll n, ll k) {
    ll res = 1;
    while (k) {
        if (k & 1)res = res * n % mod;
        n = n * n % mod;
        k >>= 1;
    }
    return res;
}

struct BerlekampMassey {
    vector<ll> BM(const vector<ll> &s) {
        vector<ll> C{1}, B{1};
        int L = 0, m = 1;
        ll b = 1;
        for (int i = 0; i < s.size(); i++) {
            ll d = s[i];
            for (int j = 1; j <= L; j++)
                d = (d + C[j] * s[i - j]) % mod;
            if (!d) {
                m++;
                continue;
            }
            auto T = C;
            ll coef = d * power(b, mod - 2) % mod;
            C.resize(max(C.size(), B.size() + m));
            for (int j = 0; j < B.size(); j++)
                C[j + m] = (C[j + m] - coef * B[j] % mod + mod) % mod;
            if (2 * L <= i) {
                L = i + 1 - L;
                B = T;
                b = d;
                m = 1;
            } else m++;
        }
        C.resize(L + 1);
        C.erase(C.begin());
        for (ll &x: C) x = (mod - x) % mod;
        return C;
    }

    ll kth(const vector<ll> &s, ll k) {
        if (k < (ll) s.size()) return s[k];
        vector<ll> c = BM(s);
        int n = c.size();
        if (!n) return 0;
        auto combine = [&](vector<ll> a, vector<ll> b) {
            vector<ll> t(2 * n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    t[i + j] = (t[i + j] + a[i] * b[j]) % mod;

            for (int i = 2 * n - 2; i >= n; i--)
                for (int j = 1; j <= n; j++)
                    t[i - j] = (t[i - j] + t[i] * c[j - 1]) % mod;

            t.resize(n);
            return t;
        };
        vector<ll> a(n), b(n);
        a[0] = 1;
        if (n == 1) b[0] = c[0];
        else b[1] = 1;

        for (; k; k >>= 1, b = combine(b, b))
            if (k & 1) a = combine(a, b);
        ll ans = 0;
        for (int i = 0; i < n; i++)
            ans = (ans + a[i] * s[i]) % mod;

        return ans;
    }
};
