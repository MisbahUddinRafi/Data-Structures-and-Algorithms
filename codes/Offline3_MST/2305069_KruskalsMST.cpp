#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
using namespace std;


int find (int u, vector<int>& parent) { 
    if (u != parent[u]) { 
        parent[u] = find(parent[u], parent); 
    } 
    return parent[u]; 
} 


void unionSet (int u, int v, vector<int>& parent, vector<int>& unionSize) { 
    int parentU = find(u, parent); 
    int parentV = find(v, parent); 
    if (parentU == parentV) return; 

    if (unionSize[parentU] > unionSize[parentV]) {
        parent[parentV] = parentU; 
        unionSize[parentU] += unionSize[parentV]; 
    } else {
        parent[parentU] = parentV; 
        unionSize[parentV] += unionSize[parentU]; 
    }
}


int main() {
    int n, m;       // n = node, m = edge
    cin >> n >> m; 

    // parent array is used as disjoint set
    vector<int> parent(n); 
    vector<int> unionSize(n, 1); 
    for (int i = 0; i < n; i++) parent[i] = i;      // initialize set

    // insert m edges
    vector<tuple<int, int, int>> edges (m);     // stores edges as {weight, start, end}
    for (int i = 0; i < m; i++) { 
        int u, v, w; 
        cin >> u >> v >> w; 
        edges[i] = {w, u, v}; 
    } 

    // insert root (not necessary for Kruskal's algorithm)
    int root; 
    cin >> root; 

    // sort edges in ascending order
    sort(edges.begin(), edges.end()); 
    
    // print sorted edges
    // cout << "sorted edges" << endl; 
    // for (int i = 0; i < m; i++) {
    //     auto& [w, u, v] = edges[i]; 
    //     cout << u << " " << v << " " << w << endl; 
    // }
    // cout << endl; 

    vector<pair<int, int>> MST;     // store the edges which are present in the MST
    int totalWeight = 0; 
    for (int i = 0; i < m; i++) {
        auto& [w, u, v] = edges[i]; 
        
        if (find(u, parent) != find(v, parent)) {       // not present in same set
            unionSet(u, v, parent, unionSize); 
            MST.push_back({u, v}); 
            totalWeight += w; 
        } 
    } 

    // cout << "DSU" << endl; 
    // for (int i = 0; i < n; i++) {
    //     cout << i << " " << parent[i] << " " << unionSize[i] << endl; 
    // }
    // cout << endl; 

    cout << "Total weight " << totalWeight << endl; 
    for (auto& [u, v] : MST) {
        cout << u << " " << v << endl; 
    }

    return 0;
}