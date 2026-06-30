#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std; 

int main() { 
    int n, m;       // n = nodes, m = edges 
    cin >> n >> m; 

    // insert m edges
    vector<vector<pair<int, int>>> adjList (n); 
    for (int i = 0; i < m; i++) { 
        int u, v, w; 
        cin >> u >> v >> w; 
        adjList[u].push_back({v, w}); 
        adjList[v].push_back({u, w}); 
    }

    // insert the root
    int root; 
    cin >> root; 

    
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;   // min heap stores {cost, node} pairs
    vector<int> cost (n, INT_MAX); 
    vector<int> parent(n, -1); 
    vector<int> visited (n, false); 
    vector<pair<int, int>> MST;     // store the edges which are part of the MST {parent, child}
    
    cost[root] = 0; 
    pq.push({cost[root], root}); 
    int totalWeight = 0;  

    // construct MST
    while (!pq.empty()) {
        auto [k, u] = pq.top(); 
        pq.pop();
        
        if (k != cost[u] || visited[u]) continue;
        visited[u] = true; 
        totalWeight += k;
        if (u != root) MST.push_back({parent[u], u});       // no need to push the {parent, root} pair

        for (int i = 0; i < adjList[u].size(); i++) {
            auto& [v, w] = adjList[u][i]; 
            if (!visited[v] && w < cost[v]) {
                cost[v] = w; 
                parent[v] = u; 
                pq.push({cost[v], v}); 
            }
        }
    }

    // print final result
    cout << "Total weight " << totalWeight << endl; 
    cout << "Root node " << root << endl; 
    for (auto& [u, v] : MST) {      // u = parent, v = child
        cout << u << " " << v << endl; 
    }

    return 0;
}