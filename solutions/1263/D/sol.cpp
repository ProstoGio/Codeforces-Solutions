#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> p(200005);
vector<int> siz(200005);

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
    vector<vector<int>> v(125);
    cin>>n;
    for(int i=1; i<=n; i++)make_set(i);
    for(int i=1; i<=n; i++){
        string s;
        cin>>s;
        for(int j=0; j<s.size(); j++){
            v[s[j]].push_back(i);
        }
    }

    for(int i=97; i<=122; i++){
        for(int j=0; j+1<v[i].size(); j++){
            union_set(v[i][j], v[i][j+1]);
        }
    }

    int cnt=0;
    for(int i=1; i<=n; i++)if(p[i]==i)cnt++;
    
    
    cout<<cnt<<"\n";


    
    
    return 0;
}