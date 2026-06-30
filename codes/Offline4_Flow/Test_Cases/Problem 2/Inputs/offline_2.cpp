#include <iostream>
#include <algorithm>
#include <utility>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int MAXN = 520;
int cap[MAXN][MAXN] = {0};
int flow[MAXN][MAXN] = {0};
int parent[MAXN];

int N, K, M;
int S, T;

/* BFS to find augmenting path */
bool bfs()
{
    fill(parent, parent + MAXN, -1);
    queue<int> q;
    q.push(S);
    parent[S] = S;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v = 0; v <= T; v++)
        {
            if (parent[v] == -1 && cap[u][v] - flow[u][v] > 0)
            {
                parent[v] = u;
                if (v == T)
                    return true;
                q.push(v);
            }
        }
    }
    return false;
}

/* Edmonds–Karp */
int maxFlow()
{
    int total = 0;

    while (bfs())
    {
        int aug = INT_MAX;
        for (int v = T; v != S; v = parent[v])
        {
            int u = parent[v];
            aug = min(aug, cap[u][v] - flow[u][v]);
        }

        for (int v = T; v != S; v = parent[v])
        {
            int u = parent[v];
            flow[u][v] += aug;
            flow[v][u] -= aug;
        }

        total += aug;
    }
    return total;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K >> M;

    S = N;
    T = N + 1;

    // Source -> Officers
    for (int i = 0; i < K; i++)
    {
        cap[S][i] = 1;
    }

    // Agents -> Sink
    for (int i = K; i < N; i++)
    {
        cap[i][T] = 1;
    }

    // Compatibility edges (Officer -> Agent)
    int u, v;
    for (int i = 0; i < M; i++)
    {
        cin >> u >> v;
        cap[u][v] = 1;
    }

    int result = maxFlow();
    cout << result << "\n";

    // Extract matching
    for (int i = 0; i < K; i++)
    {
        for (int j = K; j < N; j++)
        {
            if (flow[i][j] == 1)
            {
                cout << i << " " << j << "\n";
            }
        }
    }

    return 0;
}