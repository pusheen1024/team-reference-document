struct edge {
    int to, flow, cap;
};
vector<edge> edges;
int remain(int e) {
    return edges[e].cap - edges[e].flow;
}
void push(int e, int flow) {
    edges[e].flow += flow;
    edges[e^1].flow -= flow;
}
vector<int> g[N];
int dist[N];
int edge_pointer[N];

void add_edge(int u, int v, int c, bool both) {
    g[u].push_back(edges.size());
    edges.push_back({v, 0, c});
    g[v].push_back(edges.size());
    edges.push_back({u, 0, c * both});
}
bool bfs(int n, int s, int t, int threshold) {
    fill(dist, dist + n, INF);
    dist[s] = 0;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
        auto u = q.front();
        q.pop();
        for (auto e : g[u]) {
            int v = edges[e].to;
            if (dist[v] == INF && remain(e) >= threshold) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist[t] != INF;
}
bool dfs(int u, int t, int threshold) {
    if (u == t) return true;
    for (; edge_pointer[u] < g[u].size(); edge_pointer[u]++) {
        int e = g[u][edge_pointer[u]];
        int v = edges[e].to;
        if (remain(e) >= threshold && dist[v] == dist[u] + 1 && dfs(v, t, threshold)) {
            push(e, threshold);
            return true;
        }
    }
    return false;
}
int max_flow(int n, int s, int t) {
    int result = 0;
    for (int deg = 29; ~deg; deg--) {
        while (bfs(n, s, t, (1 << deg))) {
            fill(edge_pointer, edge_pointer + n, 0);
            while (dfs(s, t, (1 << deg)))
                result += (1 << deg);
        }
    }
    return result;
}
