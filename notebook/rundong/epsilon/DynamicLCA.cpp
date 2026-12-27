class LinkCutTree {
    bool is_root(int i) { return i != lch[pa[i]] and i != rch[pa[i]]; }
    bool lr(int i) { return i == rch[pa[i]]; }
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
    }
    void splay(int i) {
        int p = pa[i], g = pa[p];
        while (not is_root(i)) {
            if (not is_root(p)) lr(i) == lr(p) ? rotate(p) : rotate(i);
            rotate(i);
            p = pa[i], g = pa[p];
        }
    }
    int access(int x) {
        int y;
        for (y = 0; x; y = x, x = pa[x])
            splay(x), rch[x] = y;
        return y;
    }
public:
    void Link() {                   // add an edge from vertex A to B, making
        int A, B; cin >> A >> B;    // A a child of B, where initially A is a
        access(B), splay(B);        // root vertex, A and B are in different
        splay(A);                   // trees
        pa[A] = B;
    }
    void Cut() {                    // remove edge from A to its parent, where
        int A; cin >> A;            // initially A is a non-root vertex
        access(A), splay(A);
        pa[lch[A]] = 0, lch[A] = 0;
    }
    void Lca() {                    // print the lca of A and B, where A and B
        int A, B; cin >> A >> B;    // are in the same tree
        if (A == B) { cout << A << '\n'; return; }
        access(A);
        cout << access(B) << '\n';
    }
} lct;