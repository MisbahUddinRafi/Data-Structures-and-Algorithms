/*
Problem 1: Cheapest Route with One Coupon 
You are analyzing a global flight network centered around Dhaka (DAC). 
A traveler wants to fly from Syrjälä International Terminal Hazrat Shahjalal International Airport 
to London Heathrow Airport. Each flight between countries has a fixed ticket price. The traveler 
has one international discount coupon that can be used to halve the cost of any one flight in the 
journey. (If the cost is x, it becomes ⌊x/2⌋) 
You are given a list of international flights with their prices. Find the minimum possible travel 
cost from Dhaka to London. 
Input 
The first input line has two integers n and m, the number of airports and flight connections. The 
cities are numbered 1,2,…,n. Airport 1 is Hazrat Shahjalal International Airport, and airport n is 
London Heathrow Airport. 
After this there are m lines describing the flights. Each line has three integers a, b, and c: a flight 
begins at city a, ends at city b, and its price is c. Each flight is unidirectional. 
You can assume that it is always possible to get from Dhaka to London. 
Output 
Print one integer: the price of the cheapest route from Dhaka and London. 
Constraints 
● 2 ≤ n ≤ 10e5 
● 1 ≤ m ≤ 10e5 
● 1 ≤ a, b ≤ n 
● 1 ≤ c ≤ 10e9 
Input 
3 4 
1 2 3 
2 3 1 
1 3 7 
2 1 5 
Output 
2 

*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std; 

// INFINITY: 
const long long INF = 1e18; 

long long minimumCost(vector<pair<int, long long>> graph[], int n) {
    vector<long long> cost (n+1, INF);      // store the minimum cost to reach vertex i from 1
    vector<long long> max (n+1, 0);         // store the weight of the path on which the coupon was applied
    vector<bool> visited (n+1, false); 
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;       // stores {cost, node} pairs

    // starting vertex = 1: 
    cost[1] = 0; 
    max[1] = 0; 
    pq.push({cost[1], 1}); 

    // calculate the minimum cost to reach each node from 1:  
    while (!pq.empty()) { 
        auto& node = pq.top(); 
        long long c = node.first; 
        int u = node.second; 
        pq.pop(); 
        visited[u] = true;          // mark u as visited 
        
        if (c != cost[u]) continue;     // ignore the repeated node 
        if (u == n) break;              // break if final node is reached 

        // try to relax the costs of adjacent nodes: 
        for (auto& adj : graph[u]) { 
            int v = adj.first; 
            long long w = adj.second; 

            // u = starting node 
            // v = ending node 
            // w = weight 

            if (!visited[v]) {
                long long x = cost[u] + w;          // coupon is applied before reaching u
                long long y = cost[u] - max[u]/2 + max[u] + w/2;    // coupon is applied in this path (u->v)
                bool updated = false; 

                if (x < cost[v]) {
                    cost[v] = x;
                    max[v] = max[u];        // coupon was applied before reaching u
                    updated = true; 
                }

                if (y < cost[v]) {
                    cost[v] = y; 
                    max[v] = w;             // coupon is applied to this edge (u->v)
                    updated = true; 
                }

                if (updated) {
                    pq.push ({cost[v], v}); 
                }
            }
        }
    }

    return cost[n];     // minimum cost to reach n from 1
}


int main() {
    int n, m;       // n = number of nodes, m = number of edges
    cin >> n >> m; 
    vector<pair<int, long long>> graph[n+1];    // adjacency list
    for (int i = 0; i < m; i++) {
        int a, b; 
        long long c; 
        cin >> a >> b >> c;         // a = starting vertex, b = ending vertex, c = cost/weight of edge
        graph[a].push_back({b, c});  
    }

    // apply Dijkstra:  
    cout << minimumCost(graph, n) << endl;
    return 0;

}

