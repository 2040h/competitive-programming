#include <bits/stdc++.h>
using namespace std;
#define for1(i, n) for(int i = 1; i <= (n); ++i)
#define repeat(n) for1(_, n)
#define forn(i, n) for(int i = 0; i < (n); ++i)
#define chmin(a, b) ((a) = min(a, b))
#define chmax(a, b) ((a) = max(a, b))
#define dbg(x) { auto tttt = (x); cout << #x << " = " << tttt << endl; }
using ll = long long;
using vi = vector<int>;
using ii = pair<int, int>;
using edge_t = pair<int, ii>;


const int MAXN = 2e4 + 10;
const int MAXM = 5e4 + 10;
const int MAXQ = MAXM;
const int NN = MAXN + MAXM;
int n, m, q;
int lch[NN], rch[NN], pa[NN], stk[NN], r = 0;
bool rev[NN];
int key[NN]; ii info[NN];
class LinkCutTree {
    void up(int i) {
        info[i] = { key[i], i - n };
        if (info[lch[i]] > info[i]) info[i] = info[lch[i]];
        if (info[rch[i]] > info[i]) info[i] = info[rch[i]];
    }
    void reverse(int i) { swap(lch[i], rch[i]), rev[i] ^= 1; }
    void push(int i) { if (rev[i]) reverse(lch[i]), reverse(rch[i]), rev[i] = 0; }
    bool lr(int i) { return i == rch[pa[i]]; }
    bool is_root(int i) { return i != lch[pa[i]] and i != rch[pa[i]]; }
    void rotate(int i) {
        int p = pa[i], g = pa[p];
        if (lr(i)) {
            rch[p] = lch[i]; if (rch[p]) pa[rch[p]] = p; lch[i] = p;
        } else {
            lch[p] = rch[i]; if (lch[p]) pa[lch[p]] = p; rch[i] = p;
        }
        if (not is_root(p)) (lr(p) ? rch[g] : lch[g]) = i;
        pa[p] = i, pa[i] = g, up(p), up(i);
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
    void split(int x, int y) {
        makeroot(x), access(y), splay(y);
    }
    ii query(int x, int y) {
        split(x, y);
        return info[y];
    }
    int c2 = 0;
    vector<int> history;
    int u[NN], v[NN];
    void rollback() {
        int data = history.back(); history.pop_back();
        int e = data >> 1;
        bool is_cut = data & 1;
        if (is_cut) {
            link(u[e], e + n), link(v[e], e + n);
            mst_weight += key[e + n];
        } else {
            cut(u[e], e + n), cut(v[e], e + n);
            mst_weight -= key[e + n];
            c2--;
        }
    }
public:
    ll mst_weight = 0;
    void add_edge(edge_t cxy) {
        auto [c, xy] = cxy;
        auto [x, y] = xy;
        if (connected(x, y)) {
            auto [w, e] = query(x, y);
            if (w <= c) return;
            cut(u[e], e + n), cut(v[e], e + n);
            mst_weight -= w;
            history.push_back(e << 1 | 1);
        }
        int e = ++c2;
        u[e] = x, v[e] = y;
        info[e + n] = { key[e + n] = c, e };
        link(u[e], e + n), link(v[e], e + n);
        mst_weight += c;
        history.push_back(e << 1);
    }
    int get_timestamp() { return history.size(); }
    void rollback(int timestamp) { while (history.size() > timestamp) rollback(); }
} lct;


ll ans[MAXQ];

class SegmentTree {
    vector<edge_t> info[4 << __lg(MAXQ)];
    #define LEFT 2*p, l, m 
    #define RIGHT 2*p+1, m+1, r 
    #define IN_RANGE (i <= l and r <= j)
    #define SETM int m = (l + r) / 2;
public:
    void add_edge(int i, int j, edge_t e, int p=1, int l=0, int r=q) {
        if IN_RANGE { info[p].push_back(e); return; }
        SETM
        if (i <= m) add_edge(i, j, e, LEFT);
        if (j > m) add_edge(i, j, e, RIGHT);
    }
    void answer(int p=1, int l=0, int r=q) {
        int ts = lct.get_timestamp();
        for (auto e : info[p]) lct.add_edge(e);
        
        if (l == r) ans[l] = lct.mst_weight;
        else { SETM answer(LEFT), answer(RIGHT); }
        
        lct.rollback(ts);
    }
} sgt;


int x[MAXM], y[MAXM], z[MAXM];
int start_time[MAXM];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    cin >> n >> m >> q;
    for1(i, m) cin >> x[i] >> y[i] >> z[i];
    for1(i, q) {
        int k, d; cin >> k >> d;
        sgt.add_edge(start_time[k], i - 1, { z[k], {x[k],y[k]} });
        start_time[k] = i;
        z[k] = d;
    }
    for1(i, m) {
        sgt.add_edge(start_time[i], q, { z[i], {x[i],y[i]} });
    }
    
    sgt.answer();
    for1(i, q) cout << ans[i] << '\n';
}