class SplayTree {
    void up(int i) {
        sz[i] = sz[lch[i]] + 1 + sz[rch[i]];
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
        if (goal == 0) root = i;
    }
    int _find(int rk) {
        int i = root;
        while (i)
            if (rk < sz[lch[i]]) i = lch[i];
            else if (rk < sz[lch[i]] + 1) return i;
            else rk -= sz[lch[i]] + 1, i = rch[i];
        return 0;
    }
    int make_node(int x) {
        int i = ++c1;
        sz[i] = 1, key[i] = x;
        return i;
    }
public:
    void insert(int x) {
        int n = make_node(x);
        if (root == 0) { root = n; return; }
        int p = 0, i = root, pr = 0;
        while (i)
            if (x <= key[i]) p = i, i = lch[i], pr = 0;
            else p = i, i = rch[i], pr = 1;
            
        (pr ? rch[p] : lch[p]) = n;
        pa[n] = p;
        splay(n, 0);
    }
    int order_of_key(int x) {
        int i = root, last = i;
        int ans = 0;
        while (i) {
            last = i;
            if (key[i] >= x) i = lch[i];
            else ans += sz[lch[i]] + 1, i = rch[i];
        }
        splay(last, 0);
        return ans;
    }
    int find_by_order(int k) {
        int i = _find(k);
        splay(i, 0);
        return key[i];
    }
    int pre_lower_bound(int x) {
        int i = root, last = root;
        int ans = -oo;
        while (i) {
            last = i;
            if (key[i] >= x) i = lch[i];
            else chmax(ans, key[i]), i = rch[i];
        }
        splay(last, 0);
        return ans;
    }
    int upper_bound(int x) {
        int i = root, last = root;
        int ans = oo;
        while (i) {
            last = i;
            if (key[i] <= x) i = rch[i];
            else chmin(ans, key[i]), i = lch[i];
        }
        splay(last, 0);
        return ans;
    }
    void erase(int x) {
        int k = order_of_key(x);
        int i = _find(k);
        splay(i, 0);
        if (not lch[i]) root = rch[i];
        else if (not rch[i]) root = lch[i];
        else {
            int j = _find(k + 1);
            splay(j, i);
            lch[j] = lch[i];
            pa[lch[j]] = j;
            up(j);
            root = j;
        }
        pa[root] = 0;
    }
};