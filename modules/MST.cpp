#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "../include/MST.h"

using namespace std;

struct Edge{
    int u, v, weight;
};

//to manage connected groups
vector<int> parent;
vector<int> ranking;

//find which set location is belonging to
int find(int x){
    if(parent[x]!=x)
      parent[x]=find(parent[x]);
    return parent[x];
}

//combine 2 sets by ranking to keep tree balanced
void Union(int x, int y){
    int rootx= find(x);
    int rooty= find(y);

    if(rootx==rooty){
        return;
    }
    if(ranking[rootx]< ranking[rooty]){
        parent[rootx]= rooty;
    }
    else if(ranking[rootx]> ranking[rooty]){
        parent[rooty]= rootx;
    }
    else{
        parent[rooty]= rootx;
        ranking[rootx]++;
    }
}

//searches using name and gets index of location
int getLocIndex(vector<string>& locations, string name, int num){
    for(int i=0; i<num; i++){
        if(locations[i]==name)
            return i;
    }
    //if no location with name entered output is -1
    return -1;
}

//comparing using weight of edge(cost)
bool compEdges(Edge from, Edge to){
    return from.weight<to.weight;
}

void minSpanTree(){
    int numLocations, candidateLinks;
    cout<<"number of locations and candidate links\n";
    cin>>numLocations>>candidateLinks;

    if(!cin || numLocations<=0|| candidateLinks<0){
        cout<<"invalid";
        return;
    }
    vector<string> locations(numLocations);
    cout<<"location names: \n";
    for(int i=0; i<numLocations; i++){
        cin>>locations[i];
        if(!cin){
            cout<<"invalid location";
            return;
        }
        for(int j=0; j<i; j++){
            if(locations[i]==locations[j]){
                cout<<"duplicated";
                return;
            }
        }
    }
    //storing edges
    vector<Edge> AllEdges;
    cout<<"enter link\n";
    for(int i=0; i<candidateLinks; i++){
        string from,to;
        int cost;
        cin>>from>>to>>cost;
        if(!cin){
            cout<<"invalid input";
            return;
        }

        //change name to corresponding index
        int u= getLocIndex(locations, from, numLocations);
        int v= getLocIndex(locations, to, numLocations);
        if(u==-1||v==-1){
            cout<<"unknown location";
            return;
        }
        Edge e;
        e.u=u;
        e.v=v;
        e.weight=cost;
        AllEdges.push_back(e);
    }
    sort(AllEdges.begin(),AllEdges.end(),compEdges);
    //every location has a set
    parent.resize(numLocations);
    ranking.resize(numLocations,0);

    for (int i=0; i<numLocations; i++){
        parent[i]=i;
        ranking[i]=0;
    }
    //store selected MST edge and calculate total
    vector<Edge>MST;
    int totalcost=0;
    for(int i=0; i<candidateLinks; i++){
        int u=AllEdges[i].u;
        int v=AllEdges[i].v;
        if(find(u)!=find(v)){
            MST.push_back(AllEdges[i]);
            totalcost+=AllEdges[i].weight;
            Union(u,v);
        }
        //v-1 edges
        if(MST.size()==numLocations-1)
            break;
    }
    //check if all can be connected
    if(MST.size()!=numLocations-1){
        cout<<"spanning tree does not exist and network is disconnected";
        return;
    }
    cout<<"selected mst edges: ";
    for(int i=0; i<MST.size(); i++){
        cout<<locations[MST[i].u]<<"- "<<locations[MST[i].v]<<": "
        <<MST[i].weight<<endl;
    }
    cout<<"total cost: "<<totalcost;
}

int main() {
    minSpanTree();

    return 0;
}
