#include <bits/stdc++.h>
using namespace std;
#define NeedForSpeed ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define ll long long


bool splitArray(vector<int> arr) {
    int n = arr.size(); 
    if(n < 7) return false; 

    vector<int> prefix(n); 
    prefix[0] = arr[0]; 
    for(int i = 1; i < n; i++){
        prefix[i] = prefix[i - 1] + arr[i]; 
    }

    for(int j = 3; j < n - 3; j++){
        unordered_set<int> sums; 
        for(int i = 1; i < j - 1; i++){
            int part1 = prefix[i - 1]; 
            int part2 = prefix[j - 1] - prefix[i]; 

            if(part1 == part2) sums.insert(part1); 
        }

        if(sums.empty()) continue; 

        for(int k = j + 2; k < n - 1; k++){
            int part3 = prefix[k - 1] - prefix[j]; 
            int part4 = prefix[n - 1] - prefix[k]; 

            if(part3 == part4 && sums.count(part3)) return true; 
        }
    }

    return false; 
}


int main() {
    NeedForSpeed;

    cout << (splitArray(vector<int>{1,2,1,2,1,2,1}) == true) << endl;
    cout << (splitArray(vector<int>{1,2,3,4,5,6,7}) == false) << endl;
    cout << (splitArray(vector<int>{0,0,0,0,0}) == false) << endl;
    cout << (splitArray(vector<int>{3,3,3,3,3,3}) == false) << endl;
    cout << (splitArray(vector<int>{1,1,2,1,1,2,1,1,2,1,1}) == true) << endl;

    return 0;
}