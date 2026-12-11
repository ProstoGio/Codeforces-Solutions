#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector <int> h(n);
    
    for (int i = 0; i < n; i++) {
        cin >> h[i];
    }

    int sum = 0;
    for (int i = 0; i < k; i++) {
        sum += h[i]; 
    }

    int mn = sum, ind = 0;

    for (int i = k; i < n; i++) {
        sum += h[i] - h[i - k]; 
        if (sum < mn) {
            mn = sum;
            ind = i - k + 1;
        }
    }

    cout << ind + 1;
    return 0;
}