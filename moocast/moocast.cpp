#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vll = vector<long long>;
using vvi = vector<vector<int>>;
using pii = pair<int, int>;
using vvll = vector<vll>;
vector<bool> visited;
vvll adj;
vll X;
vll Y;
vll P;

#define pb push_back
#define all(x) (x).begin(), (x).end()

void setIO(string name = "") {
    cin.tie(nullptr)->sync_with_stdio(false);
    if (!name.empty()) {
        freopen((name + ".in").c_str(), "r", stdin);
        freopen((name + ".out").c_str(), "w", stdout);
    }
}
ll dfs(int u){
    int result = 1;
    visited[u] = 1;
    for(const auto& child : adj[u]){
        if(!visited[child]){
            result+= dfs(child);
        }
    }
    return result;

}

void solve() {
    int n;
    cin >> n;
    visited.resize(n);
    adj.resize(n);
    X.resize(n);
    Y.resize(n);
    P.resize(n);

    for(int i = 0; i < n ; i++){
        cin >> X[i];
        cin >> Y[i];
        cin >> P[i];
    }

for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
        long long dx = X[i] - X[j];
        long long dy = Y[i] - Y[j];
        if (dx * dx + dy * dy <= 1LL * P[i] * P[i]) {
            adj[i].push_back(j);
        }
    }
}
ll largest = 0;
for (int i = 0; i < n; i++) {
    fill(all(visited), false); // Reset visited before every new starting cow
    largest = max(largest, dfs(i));
}
cout << largest << "\n";



}

int main() {
    setIO("moocast");
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
