#include <bits/stdc++.h>
using namespace std;
int n; // 10^4
vector<int> a(10005);
vector<int> p(10005);
vector<int> siz(10005);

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
    cin>>n;
    for(int i=1; i<=n; i++)make_set(i);

    for(int i=1; i<=n; i++){
        cin>>a[i];
        union_set(i, a[i]);
    }

    int qnt = 0;
    for(int i=1; i<=n; i++){
        if(i==p[i])qnt++;
    }

    cout<<qnt<<"\n";


    return 0;
}