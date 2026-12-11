#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> p(1000);
vector<int> siz(1000);
vector<pair<int,int>> roads;

void make_set(int v){
    p[v]=v;
    siz[v]=1;
}

int find_set(int v){
    if(v==p[v])return v;
    return p[v]=find_set(p[v]);
}

void union_set(int aa, int bb){
    int a=find_set(aa);
    int b=find_set(bb);
    if(a!=b){
        if(siz[a]<siz[b])swap(a, b);
        p[b]=a;
        siz[a]+=siz[b];
    }else{
        roads.push_back({aa, bb});
    }
}


int main(){
    cin>>n;
    for(int i=1; i<=n; i++)make_set(i);

    for(int i=0; i<n-1; i++){
        int u, v;
        cin>>u>>v;
        union_set(u, v);
    }

    vector<int> leaders;
    for(int i=1; i<=n; i++){
        if(i==p[i]){
            leaders.push_back(i);
        }
    }
    cout<<leaders.size()-1<<"\n";
    for(int i=0; i<leaders.size()-1; i++){
        cout<<roads[i].first<<" "<<roads[i].second<<" "<<leaders[i]<<" "<<leaders[i+1]<<"\n";
    }

    // for(auto i : roads){
    //     cout<<i.first<<" "<<i.second<<"\n";
    // }

    return 0;
}