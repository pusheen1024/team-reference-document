// opt[i][j] <= opt[i][j + 1]
void solve(int l, int r, int L, int R, int k) {
    if (l > r) return;
    int t = (l + r) / 2;
	int opt = L;
    for (int i = L; i <= min(R, t); i++) { 
        int val = f[i + 1][k - 1] + cost(i, j);
        if (val < f[t][k]) {
            f[t][k] = val;
            opt = i;
        }
    }
    solve(l, t - 1, L, opt, k);
    solve(t + 1, r, opt, R, k);
}
