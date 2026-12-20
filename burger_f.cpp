// 暴力版 C_f：枚举所有状态，用 Dijkstra 求最短路
// 状态 (node, sum)，转移：
//   1) 沿树边走到子节点，代价 +1，sum += a[child]
//   2) reset 回根，代价 0，sum = sum / 2
// 适合小数据验证

#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int w; // 0 or 1
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, X;
    if (!(cin >> N >> X)) return 0;
    
    vector<int> a(N + 1);
    for (int i = 1; i <= N; i++) cin >> a[i];
    
    vector<vector<int>> children(N + 1);
    for (int i = 2; i <= N; i++) {
        int p; cin >> p;
        children[p].push_back(i);
    }
    
    // dist[node][sum] = min cost
    const long long INF = 1e18;
    vector<vector<long long>> dist(N + 1, vector<long long>(X + 1, INF));
    
    // (cost, node, sum)
    using T = tuple<long long, int, int>;
    priority_queue<T, vector<T>, greater<T>> pq;
    
    dist[1][1] = 0;
    pq.emplace(0LL, 1, 1);
    
    long long ans = -1;
    while (!pq.empty()) {
        auto [cost, u, sum] = pq.top();
        pq.pop();
        
        if (sum == X) {
            ans = cost;
            break;
        }
        
        if (cost != dist[u][sum]) continue;
        
        // 转移 1：沿树边走到子节点，代价 +1
        for (int v : children[u]) {
            int nsum = sum + a[v];
            if (nsum > X) continue;
            long long ncost = cost + 1;
            if (ncost < dist[v][nsum]) {
                dist[v][nsum] = ncost;
                pq.emplace(ncost, v, nsum);
            }
        }
        
        // 转移 2：reset 回根，代价 0，sum 减半
        if (u != 1) {
            int nsum = sum / 2;
            if (dist[1][nsum] > cost) {
                dist[1][nsum] = cost;
                pq.emplace(cost, 1, nsum);
            }
        }
    }
    if(ans==-1) {
        puts("hamburger");
    }
    else cout << ans << "\n";
    return 0;
}