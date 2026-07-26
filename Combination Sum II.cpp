#include <bits/stdc++.h>
using namespace std;
#define NeedForSpeed ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define ll long long

vector<vector<int>> combinationSum2(vector<int> candidates, int target) {
    vector<vector<int>> res;
    vector<int> curr;

    auto backtrack = [&](auto& self, int start, int remain) -> void {
        if(remain == 0){
            res.push_back(curr);
            return;
        }
        for(int i = start; i < candidates.size(); i++){
            if(candidates[i] > remain) break;
            if(i > start && candidates[i] == candidates[i - 1]) continue;

            curr.push_back(candidates[i]);
            self(self, i + 1, remain - candidates[i]);
            curr.pop_back();
        }
    };
    sort(candidates.begin(), candidates.end());
    backtrack(backtrack, 0, target); 
    return res; 
}

int main() {
    NeedForSpeed;

    cout << (combinationSum2(vector<int>{10,1,2,7,6,1,5}, 8) == vector<vector<int>>{{1,1,6},{1,2,5},{1,7},{2,6}}) << endl;
    cout << (combinationSum2(vector<int>{2,5,2,1,2}, 5) == vector<vector<int>>{{1,2,2},{5}}) << endl;
    cout << (combinationSum2(vector<int>{1,1}, 1) == vector<vector<int>>{{1}}) << endl;
    cout << (combinationSum2(vector<int>{3,1,3,5,1,1}, 8) == vector<vector<int>>{{1,1,1,5},{1,1,3,3},{3,5}}) << endl;
    cout << (combinationSum2(vector<int>{4,4,2,1,4,2,2,1,3}, 6) == vector<vector<int>>{{1,1,2,2},{1,1,4},{1,2,3},{2,2,2},{2,4}}) << endl;

    return 0;
}