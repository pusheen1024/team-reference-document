uniform_int_distribution<ll> priority_gen(0, 1e18);
struct node {
    int x, y;
    ll sum;
    int size = 1;
    char to_swap = 0;
    node *left = NULL, *right = NULL;
};
const node NONE = {0, 0, 0, 0, 0, NULL, NULL};
node get_node(const node *t) {
    if (t == NULL) return NONE;
    return *t;
}
const int M = 1e7;
node buffer[M];
int sz;
node* create_node(int x) {
    node *t = &buffer[sz++];
    t->x = x;
    t->y = priority_gen(mt64);
    t->sum = x;
    return t;
}
void push(node *t) {
    if (t == NULL) return;
    if (t->left != NULL) t->left->to_swap ^= t->to_swap;
    if (t->right != NULL) t->right->to_swap ^= t->to_swap;
    if (t->to_swap) {
        swap(t->left, t->right);
        t->to_swap ^= 1;
    }
}
void recalc(node *t) {
    if (t == NULL) return;
    push(t->left);
    push(t->right);
    node a = get_node(t->left), b = get_node(t->right);
    t->sum = t->x + a.sum + b.sum;
    t->size = 1 + a.size + b.size;
}
pair<node*, node*> splitK(node *t, int k) {
    if (t == NULL) return {NULL, NULL};
    else {
        push(t);
        int left_size = get_node(t->left).size;
        if (left_size + 1 <= k) {
            auto [t1, t2] = splitK(t->right, k - left_size - 1);
            t->right = t1;
            recalc(t);
            return {t, t2};
        }
        else {
            auto [t1, t2] = splitK(t->left, k);
            t->left = t2;
            recalc(t);
            return {t1, t};
        }
    }
}
pair<node*, node*> split(node *t, int x) {
    // {less, greater-equal}
    if (t == NULL)
        return {NULL, NULL};
    push(t);
    if (x <= t->x) {
        auto [t1, t2] = split(t->left, x);
        t->left = t2;
        recalc(t);
        return {t1, t};
    }
    else {
        auto [t1, t2] = split(t->right, x);
        t->right = t1;
        recalc(t);
        return {t, t2};
    }
}
node* merge(node *t1, node *t2) {
    if (t1 == NULL && t2 == NULL) return NULL;
    else if (t1 == NULL) return t2;
    else if (t2 == NULL) return t1;
    else if (t1->y > t2->y) {
        push(t1);
        t1->right = merge(t1->right, t2);
        recalc(t1);
        return t1;
    }
    else {
        push(t2);
        t2->left = merge(t1, t2->left);
        recalc(t2);
        return t2;
    }
}
node* unite(node *t1, node *t2) {
    if (t1 == NULL) return t2;
    if (t2 == NULL) return t1;
    push(t1);
    push(t2);
    if (t1->y < t2->y) swap(t1, t2);
    auto [t2l, t2r] = split(t2, t1->x);
    t1->left = unite(t1->left, t2l);
    t1->right = unite(t1->right, t2r);
    recalc(t1);
    return t1;
}
node* remove(node *t, int x) {
    auto [t1, t23] = split(t, x);
    auto [t2, t3] = split(t23, x + 1);
    return merge(t1, t3);
}
node* add(node *t, int x) {
    auto [t1, t2] = split(t, x);
    return merge(t1, merge(create_node(x), t2));
}
void to_vector(node *t, vector<int> &v) {
    push(t);
    if (t == NULL)
        return;
    to_vector(t->left, v);
    v.push_back(t->x);
    to_vector(t->right, v);
}
node* update(node *t, int l, int r) {
    auto [t1, t23] = splitK(t, l);
    auto [t2, t3] = splitK(t23, r + 1 - l);
    if (t2 != NULL) t2->to_swap ^= 1;
    return merge(t1, merge(t2, t3));
}
ll get_sum(node *&t, int l, int r) {
    auto [t1, t23] = splitK(t, l);
    auto [t2, t3] = splitK(t23, r + 1 - l);
    ll result = 0;
    if (t2 != NULL) result = t2->sum;
    t = merge(t1, merge(t2, t3));
    return result;
}
node* suslik_shift(node *t, int l, int r, int shift) {
    auto [t1, t23] = splitK(t, l);
    auto [t2, t3] = splitK(t23, r - l + 1);
    auto [t2l, t2r] = splitK(t2, shift);
    return merge(t1, merge(merge(t2r, t2l), t3));
}

