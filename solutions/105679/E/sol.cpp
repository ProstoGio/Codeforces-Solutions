#include <bits/stdc++.h>
using namespace std;

int main(){
    int n, x, y;
    cin>>n>>x>>y;
    if(y+x-1>n && y-x+1<1){
        cout<<"No";
        return 0;
    }
    vector<int> a;
    if(y+x-1<=n){
        int i=y;
        while(x!=0){
            a.push_back(i);
            i++;
            x--;
        }
        reverse(a.begin(), a.end());
        if(i<=n){
            for(int j=i; j<=n; j++){
                a.push_back(j);
            }
            for(int j=y-1; j>=1; j--){
                a.push_back(j);
            }
        }else{
            for(int j=y-1; j>=1; j--){
                a.push_back(j);
            }
        }
    }else if(y-x+1>=1){
        int i=y;
        while(x!=0){
            a.push_back(i);
            i--;
            x--;
        }
        reverse(a.begin(), a.end());
        if(i>=1){
            for(int j=i; j>=1; j--){
                a.push_back(j);
            }
            for(int j=y+1; j<=n; j++){
                a.push_back(j);
            }
        }else{
            for(int j=y+1; j<=n; j++){
                a.push_back(j);
            }
        }
    }
    
    cout<<"Yes\n";
    for(int i=0; i<a.size(); i++){
        cout<<a[i];
        if(i<a.size()-1)cout<<" ";
    }
    
    return 0;
}