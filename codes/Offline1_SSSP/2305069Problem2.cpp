/*
Problem 2 — Detecting a Negative Cycle 
You are given a directed graph. Using the Bellman–Ford algorithm, detect whether the network 
contains a negative cycle. 
If negative cycle exists, print any negative cycle.  
Input 
The first input line has two integers n and m, the number of nodes (numbered 1,2,....,n) and 
edges. Then, there are m lines describing the edges. Each line has three integers a, b, and c: 
directed edge from a to b with cost c.  
Output 
If there is no negative cycle, print -1. Otherwise, print the vertices of the cycle in correct order.  
Constraints 
● 2 ≤ n ≤ 10e5 
● 1 ≤ m ≤ 10e5 
● 1 ≤ a, b ≤ n 
● 1 ≤ c ≤ 10e9 

*/



#include <iostream>
#include <vector>
using namespace std;

// function prototypes: 
void printNegativeCycle(vector<tuple<int, int, long long>>& edges, vector<long long>& dist, vector<int>& parent, int n, int m); 
void BellmanFord(vector<tuple<int, int, long long>>& edges, int n, int m); 


// function for detecting the presence of a negative cycle and printing the cycle: 
void printNegativeCycle(vector<tuple<int, int, long long>>& edges, vector<long long>& dist, vector<int>& parent, int n, int m) {
    bool isPresentCycle = false; 
    int start = -1; 
    
    // try to relax for nth time: 
    for (int i = 0; i < m; i++) { 
        int a = get<0>(edges[i]); 
        int b = get<1>(edges[i]); 
        long long c = get<2>(edges[i]); 
        
        if (dist[b] > dist[a] + c) {
            isPresentCycle = true; 
            parent[b] = a; 
            start = b; 
            break; 
        }
    }

    // no negative cycle present: 
    if (!isPresentCycle) {
        cout << -1 << endl; 
        return; 
    }

    // move the starting point n times, so that it enters the cycle: 
    for (int i = 0; i < n && start != -1; i++) {
        start = parent[start]; 
    }

    // store the parent chain (because we need the reversed order)
    vector<int> result;  
    int u = start; 
    while (true) {
        result.push_back(u);  
        u = parent[u]; 
        if (u == start) break; 
    }

    // print the negative cycle: 
    for (int i = result.size()-1; i >= 0; i--) {
        cout << result[i] << " "; 
    }
    cout << endl; 

}



void BellmanFord(vector<tuple<int, int, long long>>& edges, int n, int m) {
    vector<long long> dist (n+1, 0);    // all initialized with 0, so that all vertices are reachable
    vector<int> parent (n+1, -1);       // store the parent of each node
    bool isRelaxed = true;
    
    // relax all the edges for n-1 times: 
    for (int k = 0; k < n-1 && isRelaxed; k++) {
        isRelaxed = false;     
        for (int i = 0; i < m; i++) {
            int a = get<0>(edges[i]); 
            int b = get<1>(edges[i]); 
            long long c = get<2>(edges[i]);
            if (dist[b] > dist[a] + c) {
                dist[b] = dist[a] + c; 
                parent[b] = a; 
                isRelaxed = true; 
            }
        }
    }

    // check and print the negative cycle:  
    cout << endl;       // for formatting
    printNegativeCycle(edges, dist, parent, n, m);   
}


int main() {
    int n, m;       // n = number of nodes, m = number of edges
    cin >> n >> m; 

    vector<tuple<int, int, long long>> edges (m);       // store the edges as tuple: {from, to, weight}
    for (int i = 0; i < m; i++) {
        int a, b; 
        long long c; 
        cin >> a >> b >> c;         // a = starting vertex, b = ending vertex, c = cost/weight of edge
        edges[i] = {a, b, c};  
    }

    // apply Bellman-Ford algorithm to check negative cycle: 
    BellmanFord(edges, n, m); 
    return 0;
}



/*
6 7 
1 2 3 
2 3 4 
1 4 2 
2 4 5 
4 5 -1 
6 3 -2 
5 2 3
solution: -1

6 7 
1 2 3 
2 3 4 
1 4 2 
2 4 5 
4 5 -10 
6 3 -2 
5 2 3 
solution: 2 4 5

8 10 
1 2 3 
2 3 4 
1 4 2 
2 4 5 
4 5 -1 
6 3 -2 
5 2 3 
6 8 1 
8 7 1 
7 6 -4 
solution: 6 8 7

5 8
1 2 -5
3 4 -6
5 2 2
5 3 3
3 1 1
4 5 2
2 3 2
2 5 1
solution: 2 3 1

5 6
2 1 2
1 2 3
2 3 -2
2 4 -5
5 2 2
4 5 1 
solution: 2 4 5
*/

/*

solution: -1
solution: 2 4 5
solution: 6 8 7
solution: 2 3 1
solution: 2 4 5



*/







