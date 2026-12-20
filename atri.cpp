#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
int n, q, k;
int BLOCK;

struct BlockA {
    struct Block { int l, r, len; vector<int> val; int lazy; Block() : l(0), r(0), len(0), lazy(-1) {} };
    vector<Block> blk;
    void build(const vector<int>& a) {
        BLOCK = max(1, (int)sqrt(n));
        blk.clear();
        for (int l = 1; l <= n; l += BLOCK) {
            int r = min(n, l + BLOCK - 1);
            Block b; b.l = l; b.r = r; b.len = r - l + 1;
            b.val.assign(b.len, 0); b.lazy = -1;
            for (int i = l; i <= r; ++i) b.val[i - l] = a[i];
            blk.push_back(b);
        }
    }
    void push_down(int id) {
        Block& b = blk[id];
        if (b.lazy != -1) { fill(b.val.begin(), b.val.end(), b.lazy); b.lazy = -1; }
    }
    void range_assign(int l, int r, int x) {
        int bl = (l-1)/BLOCK, br = (r-1)/BLOCK;
        if (bl == br) { push_down(bl); for (int i = l; i <= r; ++i) blk[bl].val[i-blk[bl].l]=x; return; }
        push_down(bl); for (int i = l; i <= blk[bl].r; ++i) blk[bl].val[i-blk[bl].l]=x;
        push_down(br); for (int i = blk[br].l; i <= r; ++i) blk[br].val[i-blk[br].l]=x;
        for (int id = bl+1; id <= br-1; ++id) blk[id].lazy = x;
    }
    int point_query(int pos) {
        int id = (pos-1)/BLOCK;
        if (blk[id].lazy != -1) return blk[id].lazy;
        return blk[id].val[pos-blk[id].l];
    }
    vector<int> extract(int l, int r) {
        vector<int> res(r-l+2);
        for (int i = l; i <= r; ++i) res[i-l+1] = point_query(i);
        return res;
    }
    vector<int> flatten() {
        vector<int> res(n+1);
        for (int id = 0; id < (int)blk.size(); ++id) {
            push_down(id);
            for (int i = blk[id].l; i <= blk[id].r; ++i) res[i] = blk[id].val[i-blk[id].l];
        }
        return res;
    }
} seqA;

struct BlockB {
    struct Block { int l, r, len; vector<int> val; int lazy; long long sum; Block() : l(0), r(0), len(0), lazy(-1), sum(0) {} };
    vector<Block> blk; int m;
    void build(int m_, const vector<int>& w) {
        m = m_; if (m <= 0) { blk.clear(); return; }
        blk.clear();
        for (int l = 1; l <= m; l += BLOCK) {
            int r = min(m, l+BLOCK-1);
            Block b; b.l = l; b.r = r; b.len = r-l+1;
            b.val.assign(b.len, 0); b.lazy = -1; b.sum = 0;
            for (int i = l; i <= r; ++i) { b.val[i-l] = w[i]; b.sum += w[i]; }
            blk.push_back(b);
        }
    }
    void push_down(int id) {
        Block& b = blk[id];
        if (b.lazy != -1) { fill(b.val.begin(), b.val.end(), b.lazy); b.sum = 1LL*b.len*b.lazy; b.lazy = -1; }
    }
    void range_assign(int l, int r, int x) {
        if (l > r || m == 0) return;
        int bl = (l-1)/BLOCK, br = (r-1)/BLOCK;
        if (bl == br) { push_down(bl); for (int i = l; i <= r; ++i) { int idx = i-blk[bl].l; blk[bl].sum += x-blk[bl].val[idx]; blk[bl].val[idx] = x; } return; }
        push_down(bl); for (int i = l; i <= blk[bl].r; ++i) { int idx = i-blk[bl].l; blk[bl].sum += x-blk[bl].val[idx]; blk[bl].val[idx] = x; }
        push_down(br); for (int i = blk[br].l; i <= r; ++i) { int idx = i-blk[br].l; blk[br].sum += x-blk[br].val[idx]; blk[br].val[idx] = x; }
        for (int id = bl+1; id <= br-1; ++id) { blk[id].lazy = x; blk[id].sum = 1LL*blk[id].len*x; }
    }
    long long range_sum(int l, int r) {
        if (l > r || m == 0) return 0;
        int bl = (l-1)/BLOCK, br = (r-1)/BLOCK;
        long long ans = 0;
        if (bl == br) { push_down(bl); for (int i = l; i <= r; ++i) ans += blk[bl].val[i-blk[bl].l]; return ans; }
        push_down(bl); for (int i = l; i <= blk[bl].r; ++i) ans += blk[bl].val[i-blk[bl].l];
        push_down(br); for (int i = blk[br].l; i <= r; ++i) ans += blk[br].val[i-blk[br].l];
        for (int id = bl+1; id <= br-1; ++id) ans += blk[id].sum;
        return ans;
    }
    void batch_update(const vector<pair<int,int>>& updates) {
        if (updates.empty() || m == 0) return;
        vector<vector<pair<int,int>>> group(blk.size());
        for (auto [pos, val] : updates) { if (pos < 1 || pos > m) continue; int id = (pos-1)/BLOCK; group[id].push_back({pos,val}); }
        for (int id = 0; id < (int)blk.size(); ++id) {
            if (group[id].empty()) continue;
            push_down(id);
            for (auto [pos, val] : group[id]) { int idx = pos-blk[id].l; blk[id].sum += val-blk[id].val[idx]; blk[id].val[idx] = val; }
        }
    }
    void rebuild_with_sliding_window(const vector<int>& arr) {
        int new_m = n - k + 1;
        if (new_m <= 0) { m = 0; blk.clear(); return; }
        vector<int> w(new_m+1);
        deque<int> dq;
        for (int i = 1; i <= n; ++i) {
            while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
            while (!dq.empty() && arr[dq.back()] <= arr[i]) dq.pop_back();
            dq.push_back(i);
            if (i >= k) w[i-k+1] = arr[dq.front()];
        }
        build(new_m, w);
    }
    vector<int> get_all() const {
        vector<int> res;
        for (size_t id = 0; id < blk.size(); ++id) {
            const Block& b = blk[id];
            if (b.lazy != -1) { for (int i = b.l; i <= b.r; ++i) res.push_back(b.lazy); }
            else { for (int i = b.l; i <= b.r; ++i) res.push_back(b.val[i-b.l]); }
        }
        return res;
    }
} seqW;

vector<int> sliding_window_max(const vector<int>& vals, int k, int start, int cnt) {
    vector<int> res(cnt+1);
    deque<int> dq;
    int total = (int)vals.size()-1;
    for (int i = 1; i <= total; ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && vals[dq.back()] <= vals[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k) {
            int winStart = i - k + 1;
            if (winStart >= start && winStart < start + cnt) {
                res[winStart-start+1] = vals[dq.front()];
            }
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> q >> k;
    vector<int> a(n+1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    seqA.build(a);
    vector<int> w(n-k+2);
    for (int i = 1; i <= n-k+1; ++i) { int mx = 0; for (int j = i; j <= i+k-1; ++j) mx = max(mx, a[j]); w[i] = mx; }
    seqW.build(n-k+1, w);

    while (q--) {
        int op; cin >> op;
        if (op == 1) {
            int L,R,x; cin >> L >> R >> x;
            seqA.range_assign(L, R, x);
            int ql = L, qr = R-k+1;
            if (ql <= qr) seqW.range_assign(ql, qr, x);

            vector<pair<int,int>> updates;

            int leftL = max(1, L-k+1);
            int leftR = L-1;
            if (leftL <= leftR) {
                int lstart = leftL, lend = min(n, leftR+k-1);
                vector<int> vals = seqA.extract(lstart, lend);
                int cnt = leftR-leftL+1;
                vector<int> res = sliding_window_max(vals, k, 1, cnt);
                for (int i = 0; i < cnt; ++i) updates.push_back({leftL+i, res[i+1]});
            }

            int rightL = R-k+2;
            int rightR = min(R, n-k+1);
            if (rightL <= rightR) {
                int lstart = rightL, lend = min(n, rightR+k-1);
                vector<int> vals = seqA.extract(lstart, lend);
                int cnt = rightR-rightL+1;
                vector<int> res = sliding_window_max(vals, k, 1, cnt);
                for (int i = 0; i < cnt; ++i) updates.push_back({rightL+i, res[i+1]});
            }

            seqW.batch_update(updates);

        } else if (op == 2) {
            int L,R; cin >> L >> R;
            if (R-L+1 < k) { cout << 0 << "\n"; continue; }
            int ql = L, qr = R-k+1;
            cout << seqW.range_sum(ql, qr) << "\n";
        } else {
            int new_k; cin >> new_k; k = new_k;
            vector<int> cur = seqA.flatten();
            seqW.rebuild_with_sliding_window(cur);
        }
    }
    return 0;
}