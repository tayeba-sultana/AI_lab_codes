#include<bits/stdc++.h>

using namespace std;

map <string, int> vis, dis;
map <string, string> parent;
/*
0 2 5
1 3 7
6 8 4

012345678
025137684
*/

void PrintBoard(string state)
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            cout<<state[i*3+j]<<" ";
        }
        cout<<endl;
    }
}

vector <string> Find_Neighbors(string state)
{
    vector <string> neighbors;
    int idx;
    for(int i=0;i<state.size();i++)
    {
        if(state[i]=='0')
            idx = i;
    }
    if(idx == 0)
    {
        string tmp = state;
        swap(tmp[0],tmp[1]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[0],tmp[3]);
        neighbors.push_back(tmp);
    }
    else if(idx == 1)
    {
        string tmp = state;
        swap(tmp[1],tmp[0]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[1],tmp[2]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[1],tmp[4]);
        neighbors.push_back(tmp);
    }
    else if(idx == 2)
    {
        string tmp = state;
        swap(tmp[2],tmp[1]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[2],tmp[5]);
        neighbors.push_back(tmp);
    }
    else if(idx == 3)
    {
        string tmp = state;
        swap(tmp[3],tmp[0]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[3],tmp[4]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[3],tmp[6]);
        neighbors.push_back(tmp);
    }
    else if(idx == 4)
    {
        string tmp = state;
        swap(tmp[4],tmp[1]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[4],tmp[3]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[4],tmp[5]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[4],tmp[7]);
        neighbors.push_back(tmp);
    }
    else if(idx == 5)
    {
        string tmp = state;
        swap(tmp[5],tmp[2]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[5],tmp[4]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[5],tmp[8]);
        neighbors.push_back(tmp);
    }
    else if(idx == 6)
    {
        string tmp = state;
        swap(tmp[6],tmp[3]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[6],tmp[7]);
        neighbors.push_back(tmp);
    }
    else if(idx == 7)
    {
        string tmp = state;
        swap(tmp[7],tmp[4]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[7],tmp[6]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[7],tmp[8]);
        neighbors.push_back(tmp);
    }
    else if(idx == 8)
    {
        string tmp = state;
        swap(tmp[8],tmp[5]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[8],tmp[7]);
        neighbors.push_back(tmp);
    }
    return neighbors;
}

int Heuristic(string state)
{
    int h = 0;
    for(int i=0;i<state.size();i++)
    {
        int goal_row = (state[i]-'0')/3;
        int goal_col = (state[i]-'0')%3;
        int curr_row = i/3;
        int curr_col = i%3;
        h += abs(goal_row - curr_row) + abs(goal_col - curr_col);
    }
    return h;
}

int AStarSearch_8Puzzle(string initial,string goal)
{
    priority_queue < pair <int,string>, vector <pair <int,string> >, greater <pair <int,string> > > pq;
    dis[initial] = 0;
    parent[initial] = "---";
    pq.push({dis[initial]+Heuristic(initial),initial});
    while(!pq.empty())
    {
        pair <int,string> tp = pq.top();
        string u = tp.second;
        pq.pop();
        vis[u] = 1;
        if(u == goal)
            return dis[u];
        //cout<<u<<endl;
        vector <string> neighbors = Find_Neighbors(u);
        for(int i=0;i<neighbors.size();i++)
        {
            string v = neighbors[i];
            if(vis.find(v)==vis.end())
            {
                dis[v] = dis[u] + 1;
                parent[v] = u;
                pq.push({dis[v]+Heuristic(v),v});
            }
        }
    }
}

int main()
{
    string initial, goal;
    cin>>initial>>goal;
    int cost = AStarSearch_8Puzzle(initial,goal);
    cout<<cost<<endl;
    stack <string> st;
    string current_node = goal;
    while(current_node != "---")
    {
        st.push(current_node);
        current_node = parent[current_node];
    }
    while(!st.empty())
    {
        PrintBoard(st.top());
        cout<<"   ---> "<<endl;
        st.pop();
    }
}
