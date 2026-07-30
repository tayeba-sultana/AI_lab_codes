#include<bits/stdc++.h>

using namespace std;

map <string,int > visited;
map <string, int > dist;
map <string, string> parent;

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

int BFS(string initial_state, string goal_state)
{
    visited[initial_state] = 1;
    dist[initial_state] = 0;
    queue < string > q;
    q.push(initial_state);
    while(!q.empty())
    {
        string u = q.front();
        q.pop();
        visited[u] = 1;
        if(u==goal_state)
        {
            return dist[u];
        }
        vector <string> v = Find_Neighbors(u);
        for(int i=0;i<v.size();i++)
        {
            string nbr_state = v[i];
            if(visited.find(nbr_state)==visited.end())
            {
                q.push(nbr_state);
                dist[nbr_state] = dist[u] + 1;
                parent[nbr_state] = u;
            }
        }
    }
    return -1;
}

string BoardToStr(vector < vector <int> > board)
{
//    3 2 5
//    4 1 8
//    0 6 7
//    "325418067"
    string state = "";
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            state += (board[i][j]+'0');
        }
    }
    return state;
}

vector < vector <int> > StrToBoard(string state)
{
    vector < vector <int> > board;
    for(int i=0;i<3;i++)
    {
        vector <int> tmp;
        for(int j=0;j<3;j++)
        {
            tmp.push_back(state[i*3+j]-'0');
        }
        board.push_back(tmp);
    }
    return board;
}

int main()
{
    string goal_state = "012345678", initial_state;
    vector < vector <int> > initial_board;
    for(int i=0;i<3;i++)
    {
        vector <int> ith_row;
        for(int j=0;j<3;j++)
        {
            int x;
            cin>>x;
            ith_row.push_back(x);
        }
        initial_board.push_back(ith_row);
    }
    initial_state = BoardToStr(initial_board);
    int steps = BFS(initial_state,goal_state);
    cout<< steps << endl;
    string curr_state = goal_state;
    stack <string> st;
    while(1)
    {
        st.push(curr_state);
        if(curr_state == initial_state)
            break;
        curr_state = parent[curr_state];
    }
    while(!st.empty())
    {
        vector < vector <int> > board = StrToBoard(st.top());
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                cout<<board[i][j]<< " ";
            }
            cout<<endl;
        }
        cout<<"----->"<<endl;
        st.pop();
    }
}
//312475608
