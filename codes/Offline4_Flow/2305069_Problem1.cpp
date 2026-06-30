/*

Problem 1 
In this problem, you are required to implement an algorithm to compute the 
maximum flow in a directed graph using the Ford–Fulkerson method. 
You are given a directed graph G=(V, E), where each edge (u,v) ∈ E has a 
non-negative integer capacity c(u,v). Two special vertices are designated as the 
source s and the sink t. The objective is to determine the maximum amount of flow 
that can be sent from s to t while respecting capacity constraints and flow 
conservation at intermediate vertices. 
Task Requirements 
1. You will implement the Edmonds–Karp algorithm, which uses 
breadth-first search to find augmenting paths and runs in 
 O(VE2). 
 
2. The program should output: 
○ The maximum flow value 
○ The final flow on each edge 
Input Format 
 
● The first line of input will have two space-separated non-negative integers N 
and M, the number of nodes and edges in the graph. 
● In the next M lines, there will be three space-separated integers, u, v, c 
denoting a directed edge (u, v) and its capacity c=c(u,v); (0 ≤ u, v < N) 
● The last line will contain two space-separated non-negative integers, s and t 
denoting a source and a sink respectively. 
Output Format 
● Print the maximum flow from s to t found by your algorithm in the given 
graph in the first line. 
● In the following M lines, you need to print the flow through each edge where 
each line will contain four integers in the format u v f/c denoting the flow f 
through the edge (u, v) with capacity c. 

Sample I/O  
Input 
6 10 
0 1 16 
0 2 13 
1 2 10 
1 3 12 
2 1 4 
2 4 14 
3 2 9 
3 5 20 
4 3 7 
4 5 4 
0 5 

Output 
23 
0 1 12/16 
0 2 11/13 
1 2 0/10 
1 3 12/12 
2 1 0/4 
2 4 11/14 
3 2 0/9 
3 5 19/20 
4 3 7/7 
4 5 4/4 


*/



/*

9 19 
0 1 20
0 2 30 
0 3 25
4 8 15
5 8 20
6 8 25 
7 8 15
1 4 10
1 5 15 
1 6 20 
1 7 10
2 4 12
2 5 10 
2 6 15
2 7 25 
3 4 20
3 5 15 
3 6 10 
3 7 15
0 8











*/












#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
using namespace std;



bool BFS(vector<vector<int>>& cost, vector<vector<int>>& flow, vector<int>& parent, int n, int s, int t) {
    queue<int> bfsQueue; 
    vector<bool> visited(n, false); 
    bfsQueue.push(s); 
    visited[s] = true; 
     
    while (!bfsQueue.empty()) {
        int u = bfsQueue.front(); 
        bfsQueue.pop(); 

        for (int v = 0; v < n; v++) {
            if (!visited[v] && (cost[u][v] - flow[u][v] > 0)) {
                bfsQueue.push(v); 
                parent[v] = u; 
                visited[v] = true; 
            }
        }
    }

    return visited[t]; 
}



int findBottleNeck(vector<vector<int>>& cost, vector<vector<int>>& flow, vector<int>& parent, int s, int t) {
    int bottleneck = INT_MAX; 
    int v = t; 
    while (v != s) {
        int u = parent[v]; 
        bottleneck = min(bottleneck, cost[u][v] - flow[u][v]); 
        v = u; 
    }
    return bottleneck; 
}


void updateFlow(vector<vector<int>>& cost, vector<vector<int>>& flow, vector<int>& parent, int s, int t, int bottleneck) {
    int v = t; 
    while (v != s) {
        int u = parent[v]; 
        flow[u][v] += bottleneck;
        flow[v][u] -= bottleneck;  
        v = u; 
    }
}


void printFlow(vector<vector<int>>& flow, vector<tuple<int, int, int>>& edges, int m, int s, int t) {
    for (auto& [u, v, c] : edges) {
        cout << u << " " << v << " " << max(0, flow[u][v]) << "/" << c << endl;         // ignore the negative edges (backward)
    }
}


int main() {
    int n, m;       // n = nodes, m = edges
    cin >> n >> m; 

    vector<tuple<int, int, int>> edges; 
    vector<vector<int>> cost(n, vector<int> (n, 0));        // stores edges in u, v, cost, flow format
    vector<vector<int>> flow(n, vector<int> (n, 0)); 
    for (int i = 0; i < m; i++) {
        int u, v, c; 
        cin >> u >> v >> c; 
        edges.push_back({u, v, c});   
        cost[u][v] += c;        // add to handle multiple edges
    }

    int s, t;       // s = source, t = sink
    cin >> s >> t; 


    // apply Edmonds-Karp algorithm: 
        // start from source 
        // apply BFS and reach sink
        // store the path
        // find the bottleneck for this path
        // increase flow in forward-edge
        // decrease flow in backward-edge
        // continue this until no path can be found

    int maxFlow = 0;
    bool pathAvailable = true; 
    while (true) {
        vector<int> parent(n, -1); 
        pathAvailable = BFS(cost, flow, parent, n, s, t); 
        if (!pathAvailable) break; 

        int bottleneck = findBottleNeck(cost, flow, parent, s, t); 
        updateFlow(cost, flow, parent, s, t, bottleneck); 
        maxFlow += bottleneck; 
    } 

    cout << maxFlow << endl; 
    printFlow(flow, edges, m, s, t); 

    return 0; 
} 