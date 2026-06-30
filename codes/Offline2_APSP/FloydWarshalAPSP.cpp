#include <iostream>
#include <vector>
using namespace std;

const long long INF = 1e18; 


void printAPSP(vector<vector<long long>>& dist, int n) {
    cout << endl;   // formatting
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j) continue; 
            if (dist[i][j] != INF) {
                cout << "u: "<< i << " v: " << j << " w: " << dist[i][j] << endl; 
            } else {
                cout << "u: "<< i << " v: " << j << " w: " << "INF" << endl; 
            }
        }
        cout << endl; 
    }
}

void FloydWarshal(vector<vector<pair<int, long long>>>& adjList, int n) {
    vector<vector<long long>> dist (n+1, vector<long long>(n+1, INF));

    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0; 
        for (auto& v : adjList[i]) {
            dist[i][v.first] = v.second; 
        }
    }

    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    } 


    // // detect negative cycles
    // for (int i = 1; i <= n; i++) {
    //     if (dist[i][i] < 0) {
    //         cout << "negative cycle exists" << endl; 
    //         break; 
    //     }
    // }

    // print the result
    printAPSP(dist, n); 
}


int main() {
    // take the directed graph input
    int n, m;       // n = number of nodes, m = number of edges
    cin >> n >> m; 
    
    // now store the edges: 
    vector<vector<pair<int, long long>>> adjList (n+1); 
    int a, b; 
    long long c; 
    for (int i = 0; i < m; i++) {
        cin >> a >> b >> c; 
        adjList[a].push_back({b, c}); 
    }

    FloydWarshal(adjList, n); 
    return 0;
}