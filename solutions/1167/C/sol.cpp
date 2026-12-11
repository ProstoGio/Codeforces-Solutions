#include <bits/stdc++.h>
using namespace std;
int n, m; // max n = 5 * 10^5
vector<int> p(5*1e5+1);
vector<int> siz(5*1e5+1);

void make_set(int v){
    p[v]=v;
    siz[v]=1;
}

int find_set(int v){
    if(p[v]==v){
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
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin>>n>>m;
    for(int i=1; i<=n; i++)make_set(i);

    for(int i=0; i<m; i++){
        int k;
        cin>>k;
        int u=-1;
        while(k--){
            int v;
            cin>>v;
            if(u!=-1){
                union_set(u, v);
                u=v;
            }else{
                u=v;
            }
        }
    }

    for(int i=1; i<=n; i++){
        int parent = find_set(i);
        cout<<siz[parent]<<" ";
    }
    cout<<"\n";



    return 0;
}