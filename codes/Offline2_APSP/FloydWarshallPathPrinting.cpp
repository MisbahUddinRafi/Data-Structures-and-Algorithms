#include <iostream>
#include <vector>
using namespace std;

const long long INF = 1e18;

/* print path from u to v using next matrix */
void printPath(int u, int v, vector<vector<int>>& next) {
    if (next[u][v] == -1) {
        cout << "No path";
        return;
    }
    cout << u;
    while (u != v) {
        u = next[u][v];
        cout << " -> " << u;
    }
}

/* print APSP distances + paths */
void printAPSP(vector<vector<long long>>& dist,
               vector<vector<int>>& next,
               int n) {
    cout << endl;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {

            if (i == j) continue;

            cout << "u: " << i << " v: " << j << " w: ";

            if (dist[i][j] == INF) {
                cout << "INF | path: No path\n";
            } else {
                cout << dist[i][j] << " | path: ";
                printPath(i, j, next);
                cout << "\n";
            }
        }
        cout << endl;
    }
}

void FloydWarshal(vector<vector<pair<int, long long>>>& adjList, int n) {

    vector<vector<long long>> dist(n + 1, vector<long long>(n + 1, INF));
    vector<vector<int>> next(n + 1, vector<int>(n + 1, -1));

    /* initialization */
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
        next[i][i] = i;

        for (auto& v : adjList[i]) {
            dist[i][v.first] = v.second;
            next[i][v.first] = v.first;
        }
    }

    /* Floyd–Warshall */
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {

                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    printAPSP(dist, next, n);
}

int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, long long>>> adjList(n + 1);

    int a, b;
    long long c;
    for (int i = 0; i < m; i++) {
        cin >> a >> b >> c;
        adjList[a].push_back({b, c});
    }

    FloydWarshal(adjList, n);
    return 0;
}
