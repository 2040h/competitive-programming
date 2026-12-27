struct Info {
    int pre, maxs, suf, all;
    Info operator+(Info o) const {
        int p = max(all + o.pre, pre);
        int s = max(suf + o.all, o.suf);
        int ms = max(max(maxs, suf + o.pre), o.maxs);
        int a = all + o.all;
        return { p, ms, s, a };
    }
} info[MAXN];
short set_tag[MAXN];
bool rev_tag[MAXN];
class SplayTree {
    void up(int i) {
        sz[i] = sz[lch[i]] + 1 + sz[rch[i]];
        info[i] = { key[i], key[i], key[i], key[i] };
        if (lch[i]) info[i] = info[lch[i]] + info[i];
        if (rch[i]) info[i] = info[i] + info[rch[i]];
    }
    void lazy_reverse(int i) {
        swap(lch[i], rch[i]);
        swap(info[i].pre, info[i].suf);
        rev_tag[i] = not rev_tag[i];
    }
    void lazy_set(int x, int i) {
        set_tag[i] = x;
        key[i] = x;
        if (x >= 0) info[i] = { x*sz[i], x*sz[i], x*sz[i], x*sz[i] };
        else info[i] = { x, x, x, x*sz[i] };
    }
    void push(int i) {
        if (rev_tag[i]) {
            lazy_reverse(lch[i]);
            lazy_reverse(rch[i]);
            rev_tag[i] = 0;
        }
        if (set_tag[i] != UNDEF) {
            lazy_set(set_tag[i], lch[i]);
            lazy_set(set_tag[i], rch[i]);
            set_tag[i] = UNDEF;
        }
    }
    bool lr(int i) { return i == rch[pa[i]]; }
    void rotate(int i) {
        int p = pa[i], g = pa[p];
        bool pr = lr(i), gr = lr(p);
        if (pr) {
            rch[p] = lch[i];
            if (rch[p]) pa[rch[p]] = p;
            lch[i] = p;
        } else {
            lch[p] = rch[i];
            if (lch[p]) pa[lch[p]] = p;
            rch[i] = p;
        }
        if (g) (gr ? rch[g] : lch[g]) = i;
        pa[p] = i, pa[i] = g;
        up(p), up(i);
    }
    void splay(int i, int goal) {
        int p = pa[i], g = pa[p];
        while (p != goal) {
            if (g != goal) lr(i) == lr(p) ? rotate(p) : rotate(i);
            rotate(i);
            p = pa[i], g = pa[p];
        }
        if (not goal) root = i;
    }
    int _find(int rk) {
        int i = root;
        while (i) {
            push(i);
            if (rk < sz[lch[i]]) i = lch[i];
            else if (rk < sz[lch[i]] + 1) return i;
            else rk -= sz[lch[i]] + 1, i = rch[i];
        }
        return 0;
    }
    int make_node(int x) {
        int i = ++c1;
        info[i] = { x, x, x, x };
        key[i] = x, sz[i] = 1;
        set_tag[i] = UNDEF;
        return i;
    }
public:
    void push_back(int x) {
        int n = make_node(x);
        if (not root) { root = n; return; }
        int k = sz[root];
        int i = _find(k - 1);
        splay(i, 0);
        rch[i] = n, pa[n] = i;
        up(i);
    }
    void Insert() {
        int posi, tot, c; cin >> posi >> tot;
        posi++;
        int i = _find(posi - 1);
        splay(i, 0);
        int j = _find(posi);
        splay(j, i);
        rch[i] = 0;
        up(i);
        repeat(tot) {
            cin >> c;
            i = root;
            root = make_node(c);
            lch[root] = i, pa[i] = root;
            up(root);
        }
        rch[root] = j, pa[j] = root;
        up(root);
    }
    void Delete() {
        int posi, tot; cin >> posi >> tot;
        assert(posi > 0);
        int i = _find(posi - 1);
        int j = _find(posi + tot);
        splay(i, 0);
        splay(j, i);
        lch[j] = 0;
        up(j), up(i);
    }
    void MakeSame() {
        int posi, tot, c; cin >> posi >> tot >> c;
        assert(posi > 0);
        int i = _find(posi - 1);
        int j = _find(posi + tot);
        splay(i, 0);
        splay(j, i);
        lazy_set(c, lch[j]);
        up(j), up(i);
    }
    void Reverse() {
        int posi, tot; cin >> posi >> tot;
        assert(posi > 0);
        int i = _find(posi - 1);
        int j = _find(posi + tot);
        splay(i, 0);
        splay(j, i);
        lazy_reverse(lch[j]);
        up(j), up(i);
    }
    int GetSum() {
        int posi, tot; cin >> posi >> tot;
        assert(posi > 0);
        int i = _find(posi - 1);
        int j = _find(posi + tot);
        splay(i, 0);
        splay(j, i);
        return info[lch[j]].all;
    }
    int MaxSum() {
        int i = _find(0);
        int j = _find(sz[root] - 1);
        splay(i, 0);
        splay(j, i);
        return info[lch[j]].maxs;
    }
} spt;