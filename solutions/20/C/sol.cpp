#include <bits/stdc++.h>
#define pb push_back
using namespace std;
const long long inf=10e12;
long long n, m;
vector<pair<long long,long long>> g[100001];
vector<long long> d(100001, inf);
vector<long long> p(100001);

void dijkstra(long long s){
    d[s]=0;
    priority_queue<pair<long long,long long>, vector<pair<long long,long long>>, greater<pair<long long,long long>>> pq;
    pq.push({0, s});
    while(!pq.empty()){
        long long v=pq.top().second;
        pq.pop();
        
        for(auto x : g[v]){
            long long w=x.second;
            long long u=x.first;
            
            if(d[v]+w<d[u]){
                d[u]=d[v]+w;
                p[u]=v;
                pq.push({d[u],u}); 
            }
        }
    }
}


int main(){
    
    cin>>n>>m;
    for(long long i=0; i<m; i++){
        long long u, v, w;
        cin>>u>>v>>w;
        g[u].pb({v,w});
        g[v].pb({u,w});
    }
    dijkstra(1);
    if(d[n]==inf){
        cout<<-1;
        return 0;
    }
    vector<long long> ans;
    long long i=n;
    while(i!=1){
        ans.pb(i);
        i=p[i];
    }
    ans.pb(1);
    reverse(ans.begin(), ans.end());
    for(auto x : ans){
        cout<<x<<" ";
    }//cout<<"\n";
    //cout<<d[n]<<"\n";
    
    
    
    return 0;
}