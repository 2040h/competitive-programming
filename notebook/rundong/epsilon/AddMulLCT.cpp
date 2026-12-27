class LinkCutTree {
    void up(int i) {
        info[i] = ((ll)info[lch[i]] + key[i] + info[rch[i]]) % MOD;
        sz[i] = sz[lch[i]] + 1 + sz[rch[i]];
    }
    void reverse(int i) {
        swap(lch[i], rch[i]);
        rev[i] = not rev[i];
    }
    void lazy_add(ll x, int i) {
        add_tag[i] = (add_tag[i] + x) % MOD;
        key[i] = (key[i] + x) % MOD;
        info[i] = (info[i] + x * sz[i]) % MOD;
    }
    void lazy_mul(ll x, int i) {
        add_tag[i] = add_tag[i] * x % MOD;
        mul_tag[i] = mul_tag[i] * x % MOD;
        key[i] = key[i] * x % MOD;
        info[i] = info[i] * x % MOD;
    }
    void push(int i) {
        if (rev[i]) {
            reverse(lch[i]), reverse(rch[i]);
            rev[i] = not rev[i];
        }
        if (mul_tag[i] != 1) {
            lazy_mul(mul_tag[i], lch[i]),
            lazy_mul(mul_tag[i], rch[i]);
            mul_tag[i] = 1;
        }
        if (add_tag[i]) {
            lazy_add(add_tag[i], lch[i]);
            lazy_add(add_tag[i], rch[i]);
            add_tag[i] = 0;
        }
    }
    bool lr(int i) { return i == rch[pa[i]]; }
    bool is_root(int i) { return i != lch[pa[i]] and i != rch[pa[i]]; }
    void rotate(int i) {
        int p = pa[i], g = pa[p];
        if (lr(i)) {
            rch[p] = lch[i];
            if (rch[p]) pa[rch[p]] = p;
            lch[i] = p;
        } else {
            lch[p] = rch[i];
            if (lch[p]) pa[lch[p]] = p;
            rch[i] = p;
        }
        if (not is_root(p)) (lr(p) ? rch[g] : lch[g]) = i;
        pa[p] = i, pa[i] = g;
        up(p), up(i);
    }
    void splay(int i) {
        stk[r++] = i;
        for (int j = i; not is_root(j); j = pa[j]) stk[r++] = pa[j];
        while (r) push(stk[--r]);
        while (not is_root(i)) {
            int p = pa[i];
            if (not is_root(p)) lr(i) == lr(p) ? rotate(p) : rotate(i);
            rotate(i);
        }
    }
    void access(int x) {
        for (int y = 0; x; y = x, x = pa[x])
            splay(x), rch[x] = y, up(x);
    }
    void makeroot(int x) {
        access(x), splay(x), reverse(x);
    }
    int findroot(int x) {
        access(x), splay(x), push(x);
        while (lch[x]) x = lch[x], push(x);
        splay(x);
        return x;
    }
    void split(int x, int y) {
        makeroot(x), access(y), splay(y);
    }
public:
    void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) pa[x] = y;
    }
    void cut(int x, int y) {
        makeroot(x);
        if (findroot(y) == x and rch[x] == y and lch[y] == 0)
            rch[x] = pa[y] = 0, up(x);
    }
    void mul(int x, int y, int c) {
        split(x, y);
        lazy_mul(c, y);
    }
    void add(int x, int y, int c) {
        split(x, y);
        lazy_add(c, y);
    }
    int query(int x, int y) {
        split(x, y);
        return info[y];
    }
} lct;