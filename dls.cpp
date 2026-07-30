#include<bits/stdc++.h>
using namespace std;

bool DLS(vector<vector<int>> &graph, int node, int goal, int limit, vector<bool> &visited)
{
    if (node == goal)
        return true;

    if (limit == 0)
        return false;

    visited[node] = true;

    for (int neighbor : graph[node])
    {
        if (!visited[neighbor])
        {
            if (DLS(graph, neighbor, goal, limit - 1, visited))
                return true;
        }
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

    int start, goal, limit;
    cin >> start >> goal >> limit;

    vector<bool> visited(n, false);

    if (DLS(graph, start, goal, limit, visited))
        cout << "Goal Found";
    else
        cout << "Goal Not Found";

    return 0;
}