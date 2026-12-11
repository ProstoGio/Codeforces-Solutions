#include <bits/stdc++.h>
using namespace std;
int n, m;
char c[550][550];

int main(){
    cin>>n>>m;
    if(m==1){
        for(int i=1; i<=n; i++)cout<<"*\n";
        return 0;
    }
    
    
    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            c[i][j]='#';
        }
    }
    
    int x=1, y=1;
    int dir=1;

    while(x<=n){
        c[x][y]='*';
        if(x==n)break;

        if(y==m)dir=-1;
            else if(y==1)dir=1;
        
        x++;
        y+=dir;
    }
    
    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            cout<<c[i][j];
        }
        cout<<"\n";
    }
    
    
    return 0;
}