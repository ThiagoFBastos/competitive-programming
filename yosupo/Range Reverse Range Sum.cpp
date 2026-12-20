#include <bits/stdc++.h>

using namespace std;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<long long> uid(0ll, numeric_limits<long long>::max());

struct node {
    int key;
    int v;
    long long sum;
    int rev;
    long long pry;
    int l, r;
};

constexpr int N = 2e5 + 10;
int a[N], nd, root;
node treap[N];

inline int newnode(int v) {
    auto& t = treap[nd];
    t.key = 1;
    t.sum = t.v = v;
    t.pry = uid(rng);
    t.rev = 0;
    t.l = t.r = 0;
    return nd++;
}

inline void applyRev(int t) {
    if(!t) return;
    auto& u = treap[t];
    u.rev ^= 1;
    swap(u.l, u.r);
}

inline void refresh(int t) {
    if(!t) return;

    auto& u = treap[t];

    if(u.rev) {
        u.rev = 0;
        applyRev(u.l);
        applyRev(u.r);
    }

    u.key = 1 + treap[u.l].key + treap[u.r].key;
    u.sum = u.v + treap[u.l].sum + treap[u.r].sum;
}

void split(int t, int k, int& L, int& R) {
    refresh(t);

    if(!t) {L = R = 0; return;}

    auto& u = treap[t];

    if(treap[u.l].key + 1 <= k) {
        split(u.r, k - treap[u.l].key - 1, u.r, R);
        L = t;
    } else {
        split(u.l, k, L, u.l);
        R = t;
    }

    refresh(t);
}

int merge(int t1, int t2) {
    refresh(t1);
    refresh(t2);

    if(!t1 || !t2) return t2 ? t2 : t1;

    node &T1 = treap[t1], &T2 = treap[t2];

    if(T1.pry < T2.pry) {
        T2.l = merge(t1, T2.l);
        refresh(t2);
        return t2;
    }

    T1.r = merge(T1.r, t2);

    refresh(t1);

    return t1;
}

void heapfy(int t) {
    if(!t) return;

    int u = t;
    auto& T = treap[t];

    if(T.l && treap[T.l].pry > treap[u].pry) u = T.l;
    if(T.r && treap[T.r].pry > treap[u].pry) u = T.r;

    if(u != t) {
        swap(T.pry, treap[u].pry);
        heapfy(u);
    }
}

int build(int *a, int lo, int hi) {
    if(lo > hi) return 0;

    const int m = (lo + hi) >> 1;
    const int p = newnode(a[m]);

    treap[p].l = build(a, lo, m - 1);
    treap[p].r = build(a, m + 1, hi);

    refresh(p);
    heapfy(p);

    return p;
}

void build(int *a, int n) {
    memset(&treap[0], 0, sizeof treap[0]);
    nd = 1;
    root = build(a, 0, n - 1);
}

inline void reverse(int l, int r) {
    if(l > r)
        return;

    int a, b, c;
    split(root, l - 1, a, b);
    split(b, r - l + 1, b, c);
    applyRev(b);    
    root = merge(a, merge(b, c));
}

auto query(int l, int r) {
    if(l > r)
        return 0ll;

    int a, b, c;

    split(root, l - 1, a, b);
    split(b, r - l + 1, b, c);

    auto ans = treap[b].sum;

    root = merge(a, merge(b, c));

    return ans;
}

void solve() {
    int n, q;

    cin >> n >> q;

    for(int i = 0; i < n; ++i)
        cin >> a[i];

    build(a, n);

    while(q--) {
        int t, l, r;

        cin >> t >> l >> r;

        if(t == 0)
            reverse(l + 1, r);
        else
            cout << query(l + 1, r) << '\n';
    }
}

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(0);
    int t = 1;
    //cin >> t;
    while(t--) solve();
    return 0;
}