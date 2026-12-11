#include <bits/stdc++.h>
using namespace std;

int main() {

    int k, n, w, sum_of_money=0;
    cin>>k>>n>>w;
    for(int i=1; i<=w; i++){
        sum_of_money+=i*k;
    }
    if(sum_of_money>n){
        cout<<sum_of_money-n;
    }else{
        cout<<0;
    }
    
    
    
    
    return 0;
}