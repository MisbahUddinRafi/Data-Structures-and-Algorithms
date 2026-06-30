/*

Problem 2 
The Election Commission has two distinct lists of staff who need to be paired up 
for duty at polling stations. 
● Presiding Officers (Group A) 
● Polling Agents (Group B) 
The Rule: Every polling station must have exactly one Presiding Officer and one 
Polling Agent. You are given a compatibility list showing which Officer can work 
with which Agent (based on location or language). Your goal is to form the 
maximum number of compatible pairs. 
Simplifications: 
● You do not need to check for validity. The input is guaranteed to be 
bipartite. 
● Nodes 0 to K-1 are always Presiding Officers. 
● Nodes K to N-1 are always Polling Agents. 
● Connections only exist between an Officer and an Agent. 

Input Format 
● Line 1: Three space-separated integers: N, K, M. 
○ N: Total number of staff. 
○ K: Number of Presiding Officers (IDs 0 to K-1). 
○ M: Number of compatibility entries. 
● Next M lines: Two integers u, v. 
○ This denotes that Officer u is compatible with Agent v. 
Output Format 
● Line 1: The maximum number of teams (pairs) you can form. 
● Following lines: The specific pairs (u, v) for each team. 
You have to solve this problem by reusing the maximum flow algorithm 
implemented in Problem 1. 

Sample I/O 
Input: 
6 3 4 
0 3 
0 4 
1 4 
2 5 
(Explanation: Total 6 people. 3 Officers (0, 1, 2). 3 Agents (3, 4, 5). Officer 0 can 
work with Agents 3 or 4) 
Output: 
3 
0 3 
1 4 
2 5 

*/




#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>
using namespace std;



bool BFS(vector<vector<int>>& cost, vector<vector<int>>& flow, vector<int>& parent, int n, int s, int t) {
    queue<int> bfsQueue; 
    vector<bool> visited(n+2, false); 
    bfsQueue.push(s); 
    visited[s] = true; 
     
    while (!bfsQueue.empty()) {
        int u = bfsQueue.front(); 
        bfsQueue.pop(); 

        for (int v = 0; v < n+2; v++) {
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


void updateFlow(vector<vector<int>>& flow, vector<int>& parent, int s, int t, int bottleneck) {
    int v = t; 
    cout << "Bottleneck: " << bottleneck << ": ";
    while (v != s) {
        int u = parent[v]; 
        flow[u][v] += bottleneck;
        flow[v][u] -= bottleneck;  
        cout << u << "->" << v << " ";
        v = u; 
    }
    cout << endl;
}


void printFlow(vector<vector<int>>& flow, int n, int k) {
    for (int i = 0; i < k; i++) {
        for (int j = k; j < n; j++) {
            if (flow[i][j] == 1) {
                cout << i << " " << j << endl; 
            }
        }
    }
}


int main() {
    int n, k, m;       // n = nodes, m = edges
    cin >> n >> k >> m; 

    vector<tuple<int, int, int>> edges; 
    vector<vector<int>> cost(n+2, vector<int> (n+2, 0));        // stores edges in u, v, cost format
    vector<vector<int>> flow(n+2, vector<int> (n+2, 0)); 
    for (int i = 0; i < m; i++) {
        int u, v; 
        cin >> u >> v; 
        edges.push_back({u, v, 1});   
        cost[u][v] += 1;        // add to handle multiple edges
    }

    int s = n, t = n+1;       // s = source, t = sink
    for (int i = 0; i < k; i++) cost[s][i] = 1;     // connect all nodes of group A with the source
    for (int i = k; i < n; i++) cost[i][t] = 1;     // connect all nodes of group B with the sink
    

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
        vector<int> parent(n+2, -1); 
        pathAvailable = BFS(cost, flow, parent, n, s, t); 
        if (!pathAvailable) break; 

        int bottleneck = findBottleNeck(cost, flow, parent, s, t); 
        updateFlow(flow, parent, s, t, bottleneck); 
        maxFlow += bottleneck; 
    } 

    cout << maxFlow << endl; 
    printFlow(flow, n, k); 

    return 0; 
} 