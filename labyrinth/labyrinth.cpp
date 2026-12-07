#include <bits/stdc++.h>
 
using namespace std;
using vvc = vector<vector<char>>;
using vc = vector<char>;
using pii = pair<int,int>;
 
void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;
 
    vvc board(n, vc(m, '#'));
    vector<vector<int>> dist(n, vector<int>(m, -1));
    vvc parentDir(n, vc(m, 0));
    
    pii Apos = {-1, -1};
    queue<pii> q;
 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> board[i][j];
            if (board[i][j] == 'A') {
                Apos = {i, j};
            }
        }
    }
 
    if (Apos.first == -1) return;
 
    int dy[] = {-1, 1, 0, 0};
    int dx[] = {0, 0, -1, 1};
    char dirChar[] = {'U', 'D', 'L', 'R'};
 
    q.push(Apos);
    dist[Apos.first][Apos.second] = 0;
 
    while (!q.empty()) {
        auto [y, x] = q.front();
        q.pop();
 
        if (board[y][x] == 'B') {
            string path = "";
            int curY = y, curX = x;
 
            while (curY != Apos.first || curX != Apos.second) {
                char move = parentDir[curY][curX];
                path.push_back(move);
 
                if (move == 'U') curY++;
                else if (move == 'D') curY--;
                else if (move == 'L') curX++;
                else if (move == 'R') curX--;
            }
 
            reverse(path.begin(), path.end());
            cout << "YES\n" << dist[y][x] << "\n" << path << "\n";
            return;
        }
 
        for (int i = 0; i < 4; i++) {
            int ny = y + dy[i];
            int nx = x + dx[i];
 
            if (ny < 0 || ny >= n || nx < 0 || nx >= m) continue;
            if (board[ny][nx] == '#' || dist[ny][nx] != -1) continue;
 
            dist[ny][nx] = dist[y][x] + 1;
            parentDir[ny][nx] = dirChar[i];
            q.push({ny, nx});
        }
    }   
 
    cout << "NO\n";
}
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}