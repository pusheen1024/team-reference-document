void dfs(int v, int parent, vector<vector<int>> &g, vector<int> &d, vector<int> &p, vector<int> &subtree) {
    subtree[v] = 1;
    for (int u : g[v]) {
        if (u != parent) {
            d[u] = d[v] + 1;
            p[u] = v;
            dfs(u, v, g, d, p, subtree);
            subtree[v] += subtree[u];
        }
    }
}
void centroid(int v, int n, int p, int &c, vector<vector<int>> &g, vector<int> &sz, vector<bool> &used, vector<bool> &used2) {
    used2[v] = true;
    sz[v] = 1;
    bool ok = true;
    for (int u : g[v]) {
        if (! used[u] && ! used2[u]) {
            centroid(u, n, v, c, g, sz, used, used2);
            sz[v] += sz[u];
            ok &= (sz[u] <= n / 2);
        }
    }
    ok &= (n - sz[v] - 1 <= n / 2);
    if (ok) {
        c = v;
        return;
    }
}
void recalc_size(int v, int p, int &tree_sz, vector<vector<int>> &g, vector<bool> &used) {
    tree_sz++;
    for (int u : g[v]) {
        if (u != p && ! used[u]) recalc_size(u, v, tree_sz, g, used);
    }
}
 
