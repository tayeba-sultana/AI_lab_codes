#include<bits/stdc++.h>

using namespace std;

int heu[100];
vector < pair<int,int> > adj_list[100];
int vis[100];
priority_queue < pair <int,int>, vector <pair <int,int> >, greater <pair <int,int> > > pq;
int dis[100];
int parent[100];

int AStarSearch(int start, int dest)
{
    dis[start] = 0;
    parent[start] = -1;
    pq.push({dis[start]+heu[start],start});
    while(!pq.empty())
    {
        pair <int,int> tp = pq.top();
        pq.pop();
        int u = tp.second;
        vis[u] = 1;
        if(u == dest)
            return dis[u];
        for(int i=0;i<adj_list[u].size();i++)
        {
            pair <int,int> p = adj_list[u][i];
            int v = p.first;
            int w = p.second;
            if(!vis[v])
            {
                dis[v] = dis[u] + w;
                pq.push({dis[v]+heu[v],v});
                parent[v] = u;
            }
        }
    }
}

int main()
{
    int nodes, edges;
    cin>>nodes>>edges;
    for(int i=1;i<=edges;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        adj_list[u].push_back({v,w});
    }
    for(int i=1;i<=nodes;i++)
    {
        cin>>heu[i];
    }
    int start, dest;
    cin>>start>>dest;
    int cost = AStarSearch(start,dest);
    cout<<cost<<endl;
    stack <int> st;
    int current_node = dest;
    while(current_node != -1)
    {
        st.push(current_node);
        current_node = parent[current_node];
    }
    while(!st.empty())
    {
        cout<<(char)(st.top()+'A'-1)<<"->";
        st.pop();
    }
}
/*
7
9
1 2 1
1 3 4
2 3 2
2 4 3
3 5 5
4 6 2
4 7 4
5 7 3
6 7 1
5
6
4
3
3
1
0
1
7
*/

