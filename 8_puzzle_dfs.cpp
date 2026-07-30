#include<bits/stdc++.h>
using namespace std;

map<string,int> visited;
map<string,string>parent;
int solved = 0;
int max_depth;

vector<string> FindNeighbors(string state){
    vector<string>neighbors;
    int idx;
    for(int i=0; i < 9; i++){
        if(state[i] == '0'){
            idx = i;
            break;
        }
    }
    if(idx == 0){
        string tmp = state;
        swap(tmp[0],tmp[1]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[0],tmp[3]);
        neighbors.push_back(tmp);
    }
    else if(idx == 1){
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
    else if(idx == 2){
        string tmp = state;
        swap(tmp[2],tmp[1]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[2],tmp[5]);
        neighbors.push_back(tmp);
    }
    else if(idx == 3){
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
    else if(idx == 4){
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
    else if(idx == 5){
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
    else if(idx == 6){
        string tmp = state;
        swap(tmp[6],tmp[3]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[6],tmp[7]);
        neighbors.push_back(tmp);
    }
    else if(idx == 7){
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
    else if(idx == 8){
        string tmp = state;
        swap(tmp[8],tmp[5]);
        neighbors.push_back(tmp);
        tmp = state;
        swap(tmp[8],tmp[7]);
        neighbors.push_back(tmp);
    }
    return neighbors;
}

void DFS(string current_state, string goal_state,int depth)
{
    if(current_state == goal_state){
        solved = 1;
        return;
    }
    visited[current_state] = 1;
    vector<string> neighbors = FindNeighbors(current_state);
    for(int i=0; i < neighbors.size(); i++){
        string child = neighbors[i];
        if(visited.find(child) == visited.end()){
            visited[child] = 1;
            parent[child] = current_state;
            if(solved) return;
            if(depth+1 <= max_depth)
            DFS(child,goal_state,depth+1);
        }
    }
}

vector<vector<int>>StringToBoard(string state){
    vector<vector<int>>board;
    for(int i=0;i<3; i++){
        vector<int>tmp;
        for(int j=0; j < 3; j++){
            tmp.push_back(state[i+3+j]-'0');
        }
        board.push_back(tmp);
    }
    return board;
}

string BoardToString(vector<vector<int>>board){
    string ret = "";
    for(int i=0; i < 3;i++){
        for(int j=0; j < 3; j++){
            ret += (board[i][j]+'0');
        }
    }
    return ret;
}

// int main(){
//     string initial_state = "312475608" , goal_state = "012345678";

//     DFS(initial_state,goal_state,0);
//     cout << solved << endl;

//     string current_state = goal_state;
//     stack <string> st;

//     while(1){
//         st.push(current_state);
//         if(current_state == initial_state)
//         break;
//         current_state = parent[current_state];
//     }
//     while(!st.empty()){
//         vector<vector<int>>board = StringToBoard(st.top());
//         for(int i=0;i<3;i++){
//             for(int j=0;j<3;j++){
//                 cout << board[i][j] << " ";
//             }
//             cout << endl;
//         }
//         cout <<"---------------------->"<<endl;
//         st.pop();
//     }
//}

int main()
{
    string initial_state = "312475608";
    string goal_state = "012345678";

    max_depth = 30;

    DFS(initial_state, goal_state, 0);

    cout << solved << endl;

    if(!solved){
        cout << "No solution\n";
        return 0;
    }

    stack<string> st;
    string current = goal_state;

    while(current != initial_state){
        st.push(current);
        current = parent[current];
    }
    st.push(initial_state);

    while(!st.empty()){
        auto board = StringToBoard(st.top());

        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++)
                cout << board[i][j] << " ";
            cout << '\n';
        }

        cout << "----------------\n";
        st.pop();
    }
}