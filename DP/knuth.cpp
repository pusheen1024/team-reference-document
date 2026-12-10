// opt[i - 1][j] <= opt[i][j] <= opt[i][j + 1]
for (int i = 1; i <= n; i++) {
    for (int j = m; j >= 1; j--) {
        for (int k = opt[i - 1][j]; k <= opt[i][j + 1]; k++) {
            int val = f[i + 1][k - 1] + cost(i, j);
            if (val < f[t][k]) {
                f[t][k] = val;
                opt[i][j] = i;
            }
        }
    }
}
