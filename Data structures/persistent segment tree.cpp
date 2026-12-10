struct node {
	int sm;
	int l;
	int r;
};
node buf[N];
int versions[N];
int cur = 0;
int make_leaf(int x) {
	buf[cur].sm = x;
	buf[cur].l = -1;
	buf[cur].r = -1;
	return cur++;
}
int make_node(int l, int r) {
	buf[cur].sm = buf[l].sm + buf[r].sm;
	buf[cur].l = l;
	buf[cur].r = r;
	return cur++;
}
int build(int l, int r) {
	if (l == r - 1) return make_leaf(a[l]);
	int m = (l + r) / 2;
	int left = build(l, m);
	int right = build(m, r);
	return make_node(left, right);
}
int add(int v, int l, int r, int pos, int val) {
	if (l == r - 1) return make_leaf(val);
	int m = (l + r) / 2;
	int left = buf[v].l;
	int right = buf[v].r;
	if (pos < m) left = add(left, l, m, pos, val);
	else right = add(right, m, r, pos, val);
	return make_node(left, right);
}
int trav(int v, int v1, int l, int r, int L, int R, int k) {
	if (L >= R) return -1;
	if (l == L && r == R && buf[v].sm - buf[v1].sm < k) return -1;
	if (l == r - 1) return l;
	int m = (l + r) / 2;
	int ans = trav(buf[v].l, buf[v1].l, l, m, L, min(R, m), k);
	int used = buf[buf[v].l].sm - buf[buf[v1].l].sm;
	if (ans == -1) ans = trav(buf[v].r, buf[v1].r, m, r, max(L, m), R, k - used);
	return ans;
}
