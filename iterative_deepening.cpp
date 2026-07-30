#include<bits/stdc++.h>
using namespace std;

bool DLS(vector<vector<int>> &graph, int node, int goal, int limit, vector<bool> &visited)
{
    if (node == goal)
        return true;

    if (limit == 0)
        return false;

    visited[node] = true;

    for (int next : graph[node])
    {
        if (!visited[next])
        {
            if (DLS(graph, next, goal, limit - 1, visited))
                return true;
        }
    }

    return false;
}

bool IDS(vector<vector<int>> &graph, int start, int goal, int maxDepth, int n)
{
    for (int depth = 0; depth <= maxDepth; depth++)
    {
        vector<bool> visited(n, false);

        if (DLS(graph, start, goal, depth, visited))
            return true;
    }

    return false;
}

int main()
{
    int n, e;
    cin >> n >> e;

    vector<vector<int>> graph(n);

    for (int i = 0; i < e; i++)
    {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);   // Directed graph
        // graph[v].push_back(u); // Uncomment for undirected graph
    }

    int start, goal, maxDepth;
    cin >> start >> goal >> maxDepth;

    if (IDS(graph, start, goal, maxDepth, n))
        cout << "Goal Found";
    else
        cout << "Goal Not Found";

    return 0;
}