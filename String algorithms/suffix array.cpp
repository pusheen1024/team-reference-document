int suf_class[N];
struct compos {
    int cls[2];
    int pos;
};
compos seg[N], buf[N];
int bucket[N], prefix[N];
int lcp[N];
s += "$";
string all = s;
sort(all.begin(), all.end());
all.erase(unique(all.begin(), all.end()), all.end());
int m = s.size();
for (int i = 0; i < m; i++)
    suf_class[i] = lower_bound(all.begin(), all.end(), s[i]) - all.begin();
for (int i = 0; i < m; i++)
    buf[i].pos = i;
for (int k = 1; k / 2 < m; k *= 2) {
    for (int i = 0; i < m; i++)
        seg[i] = {suf_class[(buf[i].pos+m-k/2)%m], suf_class[buf[i].pos], (buf[i].pos+m-k/2)%m};
    fill(bucket, bucket + m, 0);
    for (int i = 0; i < m; i++)
        bucket[seg[i].cls[0]]++;
    prefix[0] = 0;
    for (int i = 0; i + 1 < m; i++)
        prefix[i+1] = prefix[i] + bucket[i];
    for (int i = 0; i < m; i++)
        buf[prefix[seg[i].cls[0]]++] = seg[i];
    memcpy(seg, buf, m * sizeof(compos));
    suf_class[seg[0].pos] = 0;
    for (int i = 1; i < m; i++)
        suf_class[seg[i].pos] = suf_class[seg[i-1].pos] + (seg[i].cls[0] != seg[i-1].cls[0] || seg[i].cls[1] != seg[i-1].cls[1]);
}
int value = 0;
for (int i = 0; i < m; i++) {
    if (suf_class[i] + 1 == m) {
        lcp[suf_class[i]] = value = 0;
        continue;
    }
    int j = seg[suf_class[i]+1].pos;
    while (s[i+value] == s[j+value])
        value++;
    lcp[suf_class[i]] = value;
    value = max(0, value-1);
}