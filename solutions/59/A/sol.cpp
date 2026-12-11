#include <bits/stdc++.h>
#include <algorithm>
using namespace std;

int main() {

    string word; int big=0, small=0;
    cin>>word;
    for(int i=0; i<word.size(); i++){
        if(isupper(word[i]))big++;
         else small++;
    }
    if(big==small){
        for(int i=0; i<word.size(); i++){
            cout<<char(tolower(word[i]));
        }
    }else{
        if(big>small){
            for(int i=0; i<word.size(); i++){
                cout<<char(toupper(word[i]));
            }
        }else{
            for(int i=0; i<word.size(); i++){
                cout<<char(tolower(word[i]));
            }
        }
    }
    
    // if(big==small){
    //     cout<<char(tolower(word));
    // }else{
    //     if(big>small){
    //         cout<<char(toupper(word));
    //     }else{
    //         cout<<char(tolower(word));
    //     }
    // }
    
    
    
    return 0;
}