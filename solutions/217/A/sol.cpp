#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> p(150);
vector<int> siz(150);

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
        if(siz[a]<siz[b])swap(a,b);
        p[b]=a;
        siz[a]+=siz[b];
    }
}

int main(){
    vector<pair<int,int>> v;
    cin>>n;
    for(int i=1; i<=n; i++)make_set(i);
    for(int i=1; i<=n; i++){
        int x, y;
        cin>>x>>y;
        pair<int, int> coords;
        coords={x, y};
        v.push_back(coords);
    }

    for(int i=0; i<v.size(); i++){
        pair<int,int> coord1=v[i];
        int u1=i+1;
        for(int j=i+1; j<v.size(); j++){
            pair<int,int> coord2=v[j];
            int u2=j+1;
            if(coord1.first==coord2.first || coord1.second==coord2.second){
                union_set(u1, u2);
            }
        }
    }

    int qnt=0;
    for(int i=1; i<=n; i++){
        if(p[i]==i)qnt++;
        // cout<<p[i]<<" ";
    }
    // cout<<"\n";
    cout<<qnt-1<<"\n";


    return 0;
}