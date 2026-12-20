// 0-1 BFS：reset=0, 沿边=1
// 手动双端队列（用两个栈模拟），无 deque/list
// 状态: (u, sum)，dist[u][sum] = 最小代价

#include <stdio.h>
#include <algorithm>
using namespace std;

const int MAXN = 5005;
const int MAXX = 5005;
const int INF = 1e9;

// 邻接表(出边，孩子节点)
int head[MAXN], nxt[MAXN], to[MAXN];
int ecnt;
inline void addEdge(int u, int v) {
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

int a[MAXN];
int dist[MAXN][MAXX];      // 距离：-1 表示未访问

// 0-1 BFS 的两个"栈": front(代价0), back(代价1)
// 用一个中间向两边扩的数组手写双端队列
struct State { int u, sum; };
State dq[30000000];        // 3×10^7
int dq_head, dq_tail;      // dq[head..tail)
inline void dq_push_front(State s) { dq[--dq_head] = s; }
inline void dq_push_back(State s)  { dq[dq_tail++] = s; }
inline bool dq_empty() { return dq_head == dq_tail; }
inline State dq_pop_front() { return dq[dq_head++]; }

int main() {
    int N, X;
    if (scanf("%d %d", &N, &X) != 2) return 0;

    for (int i = 1; i <= N; i++) scanf("%d", &a[i]);

    for (int i = 1; i <= N; i++) head[i] = -1;
    ecnt = 0;
    for (int i = 2; i <= N; i++) {
        int p; scanf("%d", &p);
        addEdge(p, i);
    }

    for (int i = 1; i <= N; i++)
        for (int j = 0; j <= X; j++)
            dist[i][j] = INF;

    dq_head = dq_tail = 20000000;  // 留中间，前后都能 push
    dist[1][1] = 0;
    dq_push_back({1, 1});

    while (!dq_empty()) {
        State cur = dq_pop_front();
        int u = cur.u, sum = cur.sum;
        int cost = dist[u][sum];

        if (sum == X) {
            printf("%d\n", cost);
            return 0;
        }

        // 转移 1：沿树边走，代价 +1，push_back
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            int nsum = sum + a[v];
            if (nsum > X) continue;
            int ncost = cost + 1;
            if (ncost < dist[v][nsum]) {
                dist[v][nsum] = ncost;
                dq_push_back({v, nsum});
            }
        }

        // 转移 2：reset 回根，代价 +0，push_front
        if (u != 1) {
            int nsum = sum / 2;
            if (cost < dist[1][nsum]) {
                dist[1][nsum] = cost;
                dq_push_front({1, nsum});
            }
        }
    }

    puts("hamburger");
    return 0;
}
