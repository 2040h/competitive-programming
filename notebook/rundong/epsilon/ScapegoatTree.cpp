const double ALPHA = 0.7;
struct ScapegoatTree {
    int make_node(int x) {
        int i = c1++;
        key[i] = x;
        alive[i] = sz[i] = 1;
        return i;
    }
    void up(int i) {
        sz[i] = sz[lch[i]] + alive[i] + sz[rch[i]];
    }
    int build(int l, int r) {
        if (l > r) return 0;
        int m = (l + r) / 2;
        int i = tmp[m];
        lch[i] = build(l, m - 1);
        rch[i] = build(m + 1, r);
        up(i);
        return i;
    }
    void inorder(int i) {
        if (i == 0 or sz[i] == 0) return;
        inorder(lch[i]); if (alive[i]) tmp[++c2] = i; inorder(rch[i]);
    }
    int top, toppa;
    bool topside;
    void rebuild() {
        if (top == 0) return;
        c2 = 0;
        inorder(top);
        if (top == toppa) root = build(1, c2);
        else (topside ? rch[toppa] : lch[toppa]) = build(1, c2);
    }
    bool balanced(int i) {
        return ALPHA * sz[i] >= max(sz[lch[i]], sz[rch[i]]);
    }
    int add(int i, int pa, bool right, int x) {
        if (i == 0 or sz[i] == 0) return make_node(x);
        if (x <= key[i]) lch[i] = add(lch[i], i, 0, x);
        else rch[i] = add(rch[i], i, 1, x);
        up(i);
        if (not balanced(i)) top = i, toppa = pa, topside = right;
        return i;
    }
    void erase(int i, int pa, bool right, int k) {
        if (k <= sz[lch[i]]) erase(lch[i], i, 0, k);
        else if (k <= sz[lch[i]] + alive[i]) alive[i] = false;
        else erase(rch[i], i, 1, k - sz[lch[i]] - alive[i]);
        up(i);
        if (not balanced(i)) top = i, toppa = pa, topside = right;
    }
public:
    void add(int x) {
        top = toppa = 0;
        root = add(root, root, 0, x);
        rebuild();
    }
    int order_of_key(int x, int i=root) {
        if (i == 0) return 0;
        if (x <= key[i]) return order_of_key(x, lch[i]);
        return order_of_key(x, rch[i]) + alive[i] + sz[lch[i]];
    }
    void erase(int x) {
        top = toppa = 0;
        erase(root, root, 0, order_of_key(x) + 1);
        rebuild();
    }
    int find_by_order(int k, int i=root) {
        if (k < sz[lch[i]]) return find_by_order(k, lch[i]);
        else if (k < sz[lch[i]] + alive[i]) return key[i];
        else return find_by_order(k - sz[lch[i]] - alive[i], rch[i]);
    }
    int upper_bound(int x) {
        return find_by_order(order_of_key(x + 1));
    }
    int pre_lower_bound(int x) {
        return find_by_order(order_of_key(x) - 1);
    }
};