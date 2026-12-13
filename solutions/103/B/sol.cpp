#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<int> p(101);
vector<int> siz(101);

void make_set(int v){
    p[v]=v;
    siz[v]=1;
}

int find_set(int v){
    if(v==p[v]){
        return v;
    }
    return p[v]=find_set(p[v]);
}

void union_set(int a, int b){
    a=find_set(a);
    b=find_set(b);
    if(a!=b){
        if(siz[a]<siz[b])swap(a, b);
        p[b]=a;
        siz[a]+=siz[b];
    }
}

int main(){
    cin>>n>>m;
    bool ind = false;
    int cnt = 0;
    for(int i=1; i<=n; i++)make_set(i);
    for(int i=0; i<m; i++){
        int u, v;
        cin>>u>>v;
        if(find_set(u)==find_set(v)){ind=true; cnt++;}
        union_set(u,v);
    }

    set<int> leaders;
    for(int i=1; i<=n; i++){
        leaders.insert(find_set(i));
    }

    
    if(ind && cnt==1 && leaders.size()==1)cout<<"FHTAGN!\n";
        else cout<<"NO\n";
    

    return 0;
}