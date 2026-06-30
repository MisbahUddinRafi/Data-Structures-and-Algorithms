/*
There are n cities and m roads between them. Your task is to process q queries where you have 
to determine the length of the shortest route between two given cities. 
Input 
The first input line has three integers n, m and q: the number of cities, roads, and queries (1 <= 
n <= 500, 1 <= m <= n2, 1 <= q <= 105). 
Then, there are m lines describing the roads. Each line has three integers a, b and c: there is a 
road between cities a and b whose length is c (1 <= a,b <= n, 1 <= c <= 109). All roads are 
two-way roads. 
Finally, there are q lines describing the queries. Each line has two integers a and b: determine 
the length of the shortest route between cities a and b. 
Output 
Print the length of the shortest route for each query. If there is no route, print -1 instead. 
Example 
Sample Input 
4 3 5 
1 2 5 
1 3 9 
2 3 3 
1 2 
2 1 
1 3 
1 4 
3 2 
Sample Output 
5 
5 
8 
-1 
3

*/

#include <iostream>
#include <vector>
using namespace std;

const long long INF = 1e18; 

// print the solution to all the queries
void printAPSP(vector<vector<long long>>& dist, int n, vector<pair<int, int>>& queries, int q) {
    cout << endl;   // formatting
    for (int i = 0; i < q; i++) {
        auto& [a, b] = queries[i]; 
        if (dist[a][b] == INF) cout << -1 << endl; 
        else cout << dist[a][b] << endl; 
    }
}


// determine all pair shortest path using Floyd-Warshall algorithm
void FloydWarshall(vector<vector<pair<int, long long>>>& adjList, int n, vector<pair<int, int>>& queries, int q) {
    vector<vector<long long>> dist (n+1, vector<long long>(n+1, INF));

    // initialize distances
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0; 
        for (auto& v : adjList[i]) {
            int j = v.first; 
            long long c = v.second; 
            dist[i][j] = min(dist[i][j], c);     // take the minimum edge if multiple edges exist
        }
    }

    // // visualization: 
    // cout << endl << "dist matrix: " << endl;
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 1; j <= n; j++) {
    //         if (dist[i][j] == INF) cout << "INF" << " "; 
    //         else cout << dist[i][j] << " "; 
    //     }
    //     cout << endl;
    // }
    // cout << endl; 


    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);  
                }
            }
        }
    } 

    // print the result
    printAPSP(dist, n, queries, q); 
}


int main() {
    int n, m, q;       // n = number of nodes, m = number of edges, q = number of queries
    cin >> n >> m >> q; 
    
    // adjacency list: nodes = cities, edges = roads (length)
    vector<vector<pair<int, long long>>> adjList (n+1); 
    int a, b; 
    long long c; 
    for (int i = 0; i < m; i++) {
        cin >> a >> b >> c; 
        adjList[a].push_back({b, c}); 
        adjList[b].push_back({a, c}); 
    }

    vector<pair<int, int>> queries; 
    for (int i = 0; i < q; i++) {
        cin >> a >> b; 
        queries.push_back({a, b}); 
    }

    FloydWarshall(adjList, n, queries, q); 
    return 0;
}