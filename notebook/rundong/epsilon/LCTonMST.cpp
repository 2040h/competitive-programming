int key[MAXV]; ii info[MAXV]; int c2 = 0;
class LinkCutTreeOnMST {
    int u[MAXM], v[MAXM];
    void up(int i) {
        info[i] = { key[i], i - n };
        if (info[lch[i]] > info[i]) info[i] = info[lch[i]];
        if (info[rch[i]] > info[i]) info[i] = info[rch[i]];
    }
    void reverse(int i) {
        swap(lch[i], rch[i]);
        rev[i] ^= 1;
    }
    void push(int i) {
        if (rev[i]) reverse(lch[i]), reverse(rch[i]), rev[i] = 0;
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
    void link(int x, int y) {
        makeroot(x);
        if (findroot(y) != x) pa[x] = y;
    }
    void cut(int x, int y) {
        makeroot(x);
        if (findroot(y) == x and rch[x] == y and lch[y] == 0)
            rch[x] = pa[y] = 0, up(x);
    }
    bool connected(int x, int y) {
        return findroot(x) == findroot(y);
    }
public:
    void add(int x, int y, int w) {
        int e = ++c2;
        u[e] = x, v[e] = y;
        key[e + n] = w;
        info[e + n] = { w, e };
        if (connected(x, y)) {
            split(x, y);
            auto [c, idx] = info[y];
            if (w < c) {
                cut(u[idx], idx + n);
                cut(v[idx], idx + n);
                link(x, e + n);
                link(y, e + n);
            } else c2--;
        } else {
            link(x, e + n);
            link(y, e + n);
        }
    }
    int query(int x, int y) {
        split(x, y);
        return info[y].first;
    }
} lct;