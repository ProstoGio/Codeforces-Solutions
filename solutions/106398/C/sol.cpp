#include <bits/stdc++.h>
using namespace std;
int n;
int x, X, answer;
string c;
int main(){
    cin>>n;
    cin>>c;
    for(int i=0; i<n; i++){
        if(c[i]=='X')X++;
            else x++;
    }
    if(x>=X){
        for(int i=0; i<n; i++){
            if(c[i]=='x' && X<n/2){
                c[i]='X';
                answer++;
                X++;
            }else if(X==n/2){
                break;
            }
        }
        cout<<answer<<"\n";
        cout<<c<<"\n";
    }else{
        for(int i=0; i<n; i++){
            if(c[i]=='X' && x<n/2){
                c[i]='x';
                answer++;
                x++;
            }else if(x==n/2){
                break;
            }
        }
        cout<<answer<<"\n";
        cout<<c<<"\n";
    }
    
    
    return 0;
}