#include <bits/stdc++.h>
using namespace std;
#define NeedForSpeed ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define ll long long

string convert(string s, int numRows) {
    if(s.length() <= 2 || numRows == 1) return s;
    int row = 0;
    int dir = 1;
    vector<string> rows(numRows);

    for(char c : s){
        rows[row].push_back(c);
        if(row == 0) dir = 1;
        else if(row == numRows - 1) dir = -1;

        row += dir;
    }

    string ans;
    for(string& r: rows){
        ans += r;
    }

    return ans;
}

int main() {
    NeedForSpeed;

	cout << (convert("PAYPALISHIRING", 3) == "PAHNAPLSIIGYIR") << endl;
    cout << (convert("PAYPALISHIRING", 4) == "PINALSIGYAHRPI") << endl;
    cout << (convert("A", 1) == "A") << endl;

}