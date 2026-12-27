const int MAXV = 1e6;
const int MAXE = 1e7;
using flow_t = int;
using cost_t = ll;
using node_t = pair<cost_t, int>;
const flow_t FINF = 1e9;
const cost_t CINF = 1e18;

int edge_cnt = 1, head[MAXV], nxt[MAXE], to[MAXE];
flow_t cap[MAXE]; cost_t cost[MAXE];
cost_t h[MAXV], dist[MAXV];
int pred[MAXV];
struct Queue {
    bool inque[MAXV];
    int que[MAXV], h = 0, t = 0;
    void push(int x) {
        if (inque[x]) return;
        inque[que[t++] = x] = true;
        if (t >= MAXV) t = 0;
    }
    int pop() {
        if (h == t) return 0;
        int x = que[h++];
        inque[x] = false;
        if (h >= MAXV) h = 0;
        return x;
    }
} que;
struct Cmp { bool operator()(node_t a, node_t b) { return a.first > b.first; } };
priority_queue<node_t, vector<node_t>, Cmp> pq; 
struct MinCostMaxFlow {
    void _add_edge(int u, int v, flow_t w, cost_t c) {
        int e = ++edge_cnt;
        nxt[e] = head[u], to[e] = v, cap[e] = w, cost[e] = c;
        head[u] = e;
    }
    #define for_adj(e, v) for (int e = head[v]; e; e = nxt[e])
    int nV, s, t;
    void spfa() {
        for1(v, nV) h[v] = CINF;
        h[s] = 0, que.push(s);
        int v;
        while (v = que.pop()) for_adj(e, v) if (cap[e]) { // eps if flow_t double
            int u = to[e];
            cost_t c = cost[e];
            if (h[v] + c < h[u])    // eps if cost_t double
                h[u] = h[v] + c, que.push(u);
        }
    }
    cost_t dijkstra() {
        for1(v, nV) dist[v] = CINF;
        pq.push({ dist[s] = 0, s });
        while (not pq.empty()) {
            auto [d, v] = pq.top(); pq.pop();
            if (d > dist[v]) continue;
            for_adj(e, v) if (cap[e]) { // eps if flow_t double
                int u = to[e];
                cost_t c = cost[e] + h[v] - h[u];
                if (dist[v] + c < dist[u])  // eps if cost_t double
                    pq.push({ dist[u] = dist[v] + c, u }), pred[u] = e;
            }
        }
        return dist[t] < CINF ? dist[t] - h[s] + h[t] : CINF;
    }
public:
    MinCostMaxFlow(int n) : nV(n) { edge_cnt = 1; for1(v, nV) head[v] = 0; }
    void add_edge(int u, int v, flow_t w, cost_t c) {
        _add_edge(u, v, w, c), _add_edge(v, u, 0, -c);
    }
    pair<flow_t, cost_t> solve(int _s, int _t) {
        s = _s, t = _t, spfa();
        flow_t maxflow = 0;
        cost_t mincost = 0, unitcost;
        while (unitcost = dijkstra(), unitcost < CINF) {
            flow_t flow = FINF;
            for (int v = t; v != s; v = to[pred[v] ^ 1]) chmin(flow, cap[pred[v]]);
            for (int v = t; v != s; v = to[pred[v] ^ 1]) cap[pred[v]] -= flow, cap[pred[v] ^ 1] += flow;
            for1(v, nV) if (dist[v] < CINF) h[v] += dist[v];
            maxflow += flow, mincost += flow * unitcost;
        }
        return { maxflow, mincost };
    }
};