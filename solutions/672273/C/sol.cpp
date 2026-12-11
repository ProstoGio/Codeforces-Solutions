#include <bits/stdc++.h>
using namespace std;
long long n, s;
vector<long long> p;
vector<long long> freq(10);
vector<long long> temp;
void fill(vector<long long> &tmp){
    for(int i=0; i<=17; i++){
        long long k=1;
        int t=i;
        while(t!=0){
            k*=10;
            t--;
        }
        tmp.push_back(k);
    }
}

void f(long long x){
    long long factor=0;
    long long k=0, x1=x;
    while(x1!=0){x1/=10;k++;}
    while(factor<k){
        long long curr=(x%(temp[factor+1]))/temp[factor];
        long long high=x/temp[factor+1];
        long long lower=x%temp[factor];
        
        for(int d=0; d<=9; d++){
            if(d==0){
                if(curr>0){
                    freq[0]+=high*temp[factor];
                }else if(curr==0){
                    freq[0]+=(high-1)*temp[factor]+lower+1;
                }else{
                    freq[0]+=(high-1)*temp[factor];
                }
                continue;
            }
            
            if(curr>d){
                freq[d]+=(high+1)*temp[factor];
            }else if(curr==d){
                freq[d]+=high*temp[factor]+lower+1;
            }else{
                freq[d]+=high*temp[factor];
            }
        }
        
        factor++;
    }
    
}

int main(){
    p.push_back(6);
    p.push_back(2);
    p.push_back(5);
    p.push_back(5);
    p.push_back(4);
    p.push_back(5);
    p.push_back(6);
    p.push_back(3);
    p.push_back(7);
    p.push_back(6);
    fill(temp);
    cin>>n>>s;
    long long l, r;
    l=s; r=s+n-1;
    f(r);
    vector<long long> freq2=freq;
    freq.clear();
    freq.resize(10, 0);
    
    f(l-1);
    for(int i=0; i<=9; i++){
        freq[i]=freq2[i]-freq[i];
    }
    long long answer=0;
    for(int i=0; i<=9; i++){
        answer+=freq[i]*p[i];
    }
    cout<<answer;
    
    
    return 0;
}