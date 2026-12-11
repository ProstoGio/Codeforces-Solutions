#include <bits/stdc++.h>
#define pb push_back
using namespace std;
int n, m;
vector<vector<int>> g(100001);
//vector<int> used(100001);
vector<int> cnt(100001);

int main(){
    
    cin>>n>>m;
    for(int i=0; i<m; i++){
        int u, v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    
    for(int i=1; i<=n; i++){
        cnt[g[i].size()]++;
    }
    // for(int i=1; i<=n; i++){
    //     cout<<cnt[i]<<" ";
    // }cout<<endl;
    
    // bus topology: everyone has 2 neighbours except two edges whose have 1;
    // ring topology: everyone has 2 neighbours;
    // star topology: one edge has n-1 neighbours and others have only 1;
    // unknown topology: none of above;
    if(cnt[2]==n-2 && cnt[1]==2){
        cout<<"bus topology"<<"\n";
    }else if(cnt[2]==n){
        cout<<"ring topology"<<"\n";
    }else if(cnt[n-1]==1 && cnt[1]==n-1){
        cout<<"star topology"<<"\n";
    }else{
        cout<<"unknown topology"<<"\n";
    }
    
    
    // for(int i=1; i<=n; i++){
    //     cout<<i<<": ";
    //     for(int j=0; j<g[i].size(); j++){
    //         cout<<g[i][j]<<" ";
    //     }
    //     cout<<endl;
    // }
    
    
    
    
    return 0;
}