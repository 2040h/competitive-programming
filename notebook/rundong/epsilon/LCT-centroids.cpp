struct LinkCutTree {
    void up(int i) { sz[i] = sz[lch[i]] + sz[rch[i]] + 1 + vir[i]; }
    void reverse(int i) { swap(lch[i], rch[i]), rev[i] ^= 1; }
    void push(int i) { if (rev[i]) reverse(lch[i]), reverse(rch[i]), rev[i] = 0; }
    bool lr(int i) { return i == rch[pa[i]]; }
    bool notroot(int i) { return i == lch[pa[i]] or i == rch[pa[i]]; }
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
        if (notroot(p)) (lr(p) ? rch[g] : lch[g]) = i;
        pa[p] = i, pa[i] = g, up(p), up(i);
    }
    void splay(int i) {
        stk[r++] = i;
        for (int j = i; notroot(j); j = pa[j]) stk[r++] = pa[j];
        while (r) push(stk[--r]);
        while (notroot(i)) {
            int p = pa[i];
            if (notroot(p)) lr(i) == lr(p) ? rotate(p) : rotate(i);
            rotate(i);
        }
    }
    void access(int x) {
        for (int y = 0; x; y = x, x = pa[x])
            splay(x), vir[x] += sz[rch[x]], vir[x] -= sz[y], rch[x] = y, up(x);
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
    void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) pa[x] = y, vir[y] += sz[x], up(y);
    }
    int cent, S;
    void search(int x, int lpass, int rpass) {
        if (x == 0) return;
        if (lpass > S / 2 or rpass > S / 2) return;
        push(x);
        int lsize = sz[lch[x]] + lpass;
        int rsize = sz[rch[x]] + rpass;
        if (lsize <= S / 2 and rsize <= S / 2) chmin(cent, x);
        search(lch[x], lpass, rpass + 1 + vir[x] + sz[rch[x]]);
        search(rch[x], lpass + 1 + vir[x] + sz[lch[x]], rpass);
    }
    void road(int x, int y) {
        int c1 = centroid[dsu.find(x)], c2 = centroid[dsu.find(y)];
        Xor ^= c1 ^ c2;
        link(x, y);
        makeroot(c1), access(c2), splay(c2);
        S = sz[c2], cent = 1e9;
        search(c2, 0, 0);
        splay(cent);
        dsu.unite(x, y);
        centroid[dsu.find(x)] = cent;
        Xor ^= cent;
    }
} lct;
// main
    cin >> n >> q;
    dsu = DSU(n);
    for1(v, n) Xor ^= v;
    for1(v, n) centroid[v] = v;
    string op;
    repeat(q) {
        cin >> op;
        if (op[0] == 'A') {
            int x, y; cin >> x >> y;
            lct.road(x, y);
        } else if (op[0] == 'Q') {
            int x; cin >> x;
            cout << centroid[dsu.find(x)] << '\n';
        } else
            cout << Xor << '\n';
    }