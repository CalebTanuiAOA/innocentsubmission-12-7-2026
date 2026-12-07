#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vll = vector<long long>;
using vvi = vector<vector<int>>;
using pii = pair<int, int>;
using vvll = vector<vll>;

#define pb push_back
#define all(x) (x).begin(), (x).end()

struct Edge {
    int u, v, w;
};

int n, m;
vi p;
vector<Edge> edges;
vvi adj;
vi comp;

void setIO(string name = "") {
    cin.tie(nullptr)->sync_with_stdio(false);
    if (!name.empty()) {
        freopen((name + ".in").c_str(), "r", stdin);
        freopen((name + ".out").c_str(), "w", stdout);
    }
}

void dfs(int u, int c) {
    comp[u] = c;
    for (const auto& child : adj[u]) {
        if (comp[child] == -1) {
            dfs(child, c);
        }
    }
}

bool check(int min_w) {
    adj.assign(n + 1, vi());
    comp.assign(n + 1, -1);

    for (const auto& e : edges) {
        if (e.w >= min_w) {
            adj[e.u].pb(e.v);
            adj[e.v].pb(e.u);
        }
    }

    int c = 0;
    for (int i = 1; i <= n; i++) {
        if (comp[i] == -1) {
            dfs(i, c);
            c++;
        }
    }

    for (int i = 1; i <= n; i++) {
        if (comp[i] != comp[p[i]]) {
            return false;
        }
    }
    return true;
}

void solve() {
    cin >> n >> m;
    p.resize(n + 1);
    edges.resize(m);

    bool sorted = true;
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        if (p[i] != i) {
            sorted = false;
        }
    }

    int max_w = 0;
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        max_w = max(max_w, edges[i].w);
    }

    if (sorted) {
        cout << -1 << "\n";
        return;
    }

    int low = 1, high = max_w;
    int ans = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (check(mid)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    cout << ans << "\n";
}

int main() {
    setIO("wormsort");
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}