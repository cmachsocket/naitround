#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXN = 1000005;
ll tr[MAXN], sum, tx, n; // 节点值
bool vis[MAXN];
multiset<ll> ms; // 剩余未分配的节点值
bool build(ll T, int p) {
  if (p >= MAXN)
    return false;
  if (ms.size() == 1) {
    tr[p] = *ms.begin();
    vis[p] = true;
    return true;
  }
  ll M = *ms.rbegin();
  if (T >= M && (T - M) % 2 == 0) {
    ll Y = (T - M) / 2;
    auto itY = ms.find(Y);
    if (itY != ms.end()) {
      auto itM = ms.find(M);
      ms.erase(itM);
      ms.erase(itY);
      if (build(Y, p + 2)) {
        tr[p] = M, tr[p + 1] = Y,
        vis[p] = vis[p + 1] = true; // 右叶子（位置 p+1）
        return true;
      }
      ms.insert(M);
      ms.insert(Y);
    }
  }
  if (T >= 2 * M) {
    ll R = T - 2 * M;
    auto itR = ms.find(R);
    if (itR != ms.end()) {
      auto itM = ms.find(M);
      ms.erase(itM);
      ms.erase(itR);
      if (build(M, p + 2)) {
        tr[p] = R, tr[p + 1] = M, vis[p] = vis[p + 1] = true; // 右叶子
        return true;
      }
      ms.insert(M);
      ms.insert(R);
    }
  }
  return false;
}
void preorder(int p) {
  if (p < 1 || p >= MAXN || !vis[p])
    return;
  cout << tr[p];
  if (p + 2 < MAXN && vis[p + 2]) {
    cout << ' ';
    preorder(p + 2);
  }
  if (p + 1 < MAXN && vis[p + 1]) {
    cout << ' ';
    preorder(p + 1);
  }
}
int main() {
  cin >> n;
  for (int i = 0; i < n; i++) {
    cin >> tx;
    ms.insert(tx);
    sum += tx;
  }
  if (n % 2 == 1 and build(sum, 1)) {
    preorder(1);
    cout << '\n';
  } else {
    cout << "No solution\n";
  }
  return 0;
}
