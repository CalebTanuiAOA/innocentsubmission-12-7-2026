#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vc = vector<char>;
using vvc = vector<vc>;
using vvi = vector<vi>;
using pii = pair<int, int>;

int n, m;
vector<vector<pair<int, char>>> adj;
vvi dist;

void bfs() {
    dist.assign(n + 1, vi(n + 1, -1));
    queue<pii> q;
    
    dist[1][n] = 0;
    q.push({1, n});
    
    int ans = 1e9;
    
    while (!q.empty()) {
        int u = q.front().first;
        int v = q.front().second;
        q.pop();
        
        // Case 1: Even-length palindrome (both ends meet at the same vertex)
        if (u == v) {
            ans = min(ans, dist[u][v]);
            continue;
        }
        
        // Case 2: Odd-length palindrome (both ends are 1 edge apart)
        for (auto& edge : adj[u]) {
            if (edge.first == v) {
                ans = min(ans, dist[u][v] + 1);
            }
        }
        
        // Extend both ends by 1 edge with the same character
        for (auto& e1 : adj[u]) {
            for (auto& e2 : adj[v]) {
                if (e1.second == e2.second) {
                    int nxt_u = e1.first;
                    int nxt_v = e2.first;
                    if (dist[nxt_u][nxt_v] == -1) {
                        dist[nxt_u][nxt_v] = dist[u][v] + 2;
                        q.push({nxt_u, nxt_v});
                    }
                }
            }
        }
    }
    
    if (ans == 1e9) cout << -1 << "\n";
    else cout << ans << "\n";
}

void solve() {
    cin >> n >> m;
    adj.assign(n + 1, vector<pair<int, char>>());
    for (int i = 1; i <= m; i++) {
        int ai, bi;
        char ci;
        cin >> ai >> bi >> ci;
        adj[ai].push_back({bi, ci});
        adj[bi].push_back({ai, ci});
    }
    bfs();
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int tc = 1;
    // cin >> tc;
    for (int t = 1; t <= tc; t++) {
        // cout << "Case #" << t << ": ";
        solve();
    }
}