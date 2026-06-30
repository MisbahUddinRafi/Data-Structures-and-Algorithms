/*
Arbitrage is the use of discrepancies in currency exchange rates to transform one unit of a 
currency into more than one unit of the same currency. For example, suppose that 1 US Dollar 
buys 1.5 Australian Dollar, 1 Australian Dollar buys 81.85 Bangladeshi Taka, and 1 Bangladeshi 
Taka buys 0.0082 US Dollars. Then, by converting currencies, a clever trader can start with 1 
US Dollar and buy 1.5 * 81.85 * 0.0082 = 1.007 US Dollars, making a profit of 0.7 percent. 
Your job is to write a program that takes a list of currency exchange rates as input and then 
determines whether arbitrage is possible or not. 

Input 
The first line contains an integer n (1 <= n <= 100), representing the number of different 
currencies. The next n lines each contain the name of one currency. Within a name no spaces 
will appear.  
The next line contains one integer m (1 <= m <= n*n), representing the length of the table to 
follow. The last m lines each contain the name ci of a source currency, a real number rij which 
represents the exchange rate from ci to cj and a name cj of the destination currency. Note that ci 
and cj may be the same currency. Exchanges which do not appear in the table are impossible. 

Output 
Print one line telling whether arbitrage is possible or not, printing "Yes" or "No". 

Example 
Sample Input 
3 
USD 
AUD 
BDT 
3 
USD 1.5 AUD 
AUD 81.85 BDT 
BDT 0.0082 USD 
Sample Output 
Yes 

3 
USD 
AUD 
BDT 
6 
USD 1.5 AUD 
USD 122.36 BDT 
AUD 81.85 BDT 
AUD 0.66 USD 
BDT 0.012 AUD 
BDT 0.0081 USD
No 

*/


#include <iostream>
#include <vector>
#include <map>
#include <cmath>
using namespace std;

const double INF = 1e9; 
const double EPSILON = -1e-9; 


/*
idea: 
    multiplication of currencies > 1  -> arbitrage possible
    a * b * c * d > 1.0

    Floyd Warshall algorithms determines shortest path among all pairs, and also negative cycles. 
    But it uses addition and minimization. 
    To convert multiplication to addition, we take log. 
    And to use a minimization algorithm, we take negative logarithms.


    a * b * c * d > 1.0
    = loga + logb + logc + logd > 0
    = - loga - logb - logc - logd < 0
    now, we have to check whether it is possible to minimize the sum and make it less than zero. 
*/



// determine all pair shortest path using Floyd-Warshall algorithm
void FloydWarshall(vector<vector<pair<int, double>>>& adjList, int n) {
    vector<vector<double>> dist (n+1, vector<double>(n+1, INF));

    // initialize distances
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0; 
        for (auto& v : adjList[i]) {
            int j = v.first; 
            double rate = v.second; 
            dist[i][j] = min(rate, dist[i][j]);     // take the best (-log(rate)) edge if multiple edges exist
        }
    }


    // cout << endl << 0 << ". dist matrix: " << endl; 
    //     for (int i = 1; i <= n; i++) { 
    //         for (int j = 1; j <= n; j++) { 
    //             if (dist[i][j] == INF) cout << "INF" << " "; 
    //             else cout << dist[i][j] << " "; 
    //         } 
    //         cout << endl; 
    //     } 
    //     cout << endl; 


    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }

        // visualization: 
        // cout << endl << k << ". dist matrix: " << endl;
        // for (int i = 1; i <= n; i++) {
        //     for (int j = 1; j <= n; j++) {
        //         if (dist[i][j] == INF) cout << "INF" << " "; 
        //         else cout << dist[i][j] << " "; 
        //     }
        //     cout << endl;
        // }
        // cout << endl; 
    } 


    // check final result: 
    for (int i = 1; i <= n; i++) {
        if (dist[i][i] < EPSILON) {     // negative cycle exists -> arbitrage possible
            cout << "Yes" << endl; 
            return; 
        }
    }

    cout << "No" << endl;       // arbitrage not possible
    return; 
}


int main() {
    int n; 
    cin >> n;   // number of currencies

    // input: all the currency names
    map<string, int> currencies;        // assign an identifier int with the currency name
    for (int i = 1; i <= n; i++) {
        string c; 
        cin >> c; 
        currencies.insert({c, i}); 
    } 

    int m; 
    cin >> m;   // number of exchanges

    // adjacency list: nodes = currencies, edges = exchange rates
    vector<vector<pair<int, double>>> adjList (n+1);

    // input: all exchange rates 
    string a, b; 
    double rate; 
    for (int i = 0; i < m; i++) { 
        cin >> a >> rate >> b; 
        int p = currencies[a]; 
        int q = currencies[b]; 
        rate = -log(rate);  
        adjList[p].push_back({q, rate}); 
    } 

    // apply Floyd-Warshall to check if arbitrage is possible (by detecting negative cycles) 
    FloydWarshall(adjList, n); 
    return 0; 
}