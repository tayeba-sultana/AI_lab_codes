#include<bits/stdc++.h>
using namespace std;

const int N = 1e3;
int graph1[N][N];
//for unweighted graph
vector<int>graph2[N];
//for weighted graph
vector<pair<int,int>>graph2[N];
int main(){
    int n,m;
    cin >> n >> m;
    
    for(int i=0; i < m; i++){
        //for unweighted graph,input for adjacency matrix
        int v1,v2;
        cin >> v1 >> v2;
        graph[v1][v2] = 1;
        graph[v2][v1] = 1;
        //if weighted graph,input for adjacency matrix
        int v1,v2,wt;
        cin >> v1 >> v2 >> wt;
        graph[v1][v2] = wt;
        graph[v2][v1] = wt;
        //for unweighted graph,input for adjacency list
        graph2[v1].push_back(v2);
        graph2[v2].push_back(v1);
        //for weighted graph,input for adjacency list
        graph2[v1].push_back({v2,wt});
        graph2[v2].push_back({v1,wt});

        /* for adjancency matrix 
        it checks whether i,j connected or weight of i-> j in O(1) */
        if(graph1[i][j] == 1){
            //connected
        }
        graph1[i][j];
        /* for adjancency list
        it checks whether i,j connected or weight of i-> j in O(N) */
        for(child: graph2[i]){
            if(child == j){
                //connected
            }
        } //O(N)
        for(pair<int,int> child: graph2[i]){
            if(child.first == j){
                //connected
                child.second
            }
        } //O(N)

    }
    //Adjacency matrix
    //O(N^2) -> space complexity
    //N != 10^5 / N <= 10^3

    //Adjacency list
    //O(N+M) -> space complexity
    //N = 10^5

}