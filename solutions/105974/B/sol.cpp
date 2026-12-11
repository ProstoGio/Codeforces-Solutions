#include <bits/stdc++.h>
using namespace std;
const int d=64;
long long q;
vector<long long> a;
long long basis[d];
long long sz;
vector<long long> v;

long long kth_xor(long long k){
    long long res=0;
    for(int i=0; i<sz; i++){
        if(k & (1LL << i)){
            res^=v[i];
        }
    }
    return res;
}


int main(){

    cin>>q;
    while(q--){
        long long ind, val;
        cin>>ind>>val;
        if(ind==1){
            a.push_back(val);
            for(long long j=d-1; j>=0; j--){
                if(val & (1LL<<j)){
                    if(basis[j]){
                        val^=basis[j];
                    }else{
                        basis[j]=val;
                        sz++;
                        for(int i=j-1; i>=0; i--){
                            if(basis[i] && (basis[j]&(1LL<<i))){
                                basis[j]^=basis[i];
                            }
                        }
                        for(int i=j+1; i<d; i++){
                            if((basis[i]&(1LL<<j))){
                                basis[i]^=basis[j];
                            }
                        }
                        break;
                    }
                }
            }
            continue;
        }
        v.clear();

        
        for(int i=0; i<64; i++){
            if(basis[i])v.push_back(basis[i]);
        }
        
        sz=v.size();
        
        if(val>(1LL<<sz))cout<<-1<<endl;
            else cout<<kth_xor(val-1)<<endl;
    

    }


    return 0;
}
