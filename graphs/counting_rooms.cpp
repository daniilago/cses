#include <bits/stdc++.h>
using namespace std;
#define endl "\n"

int n, m;
vector<vector<pair<char, bool>>> apt;
int rooms=0;

void navigate(int i, int j){
    if (i < 0 || i >= n || j < 0 || j >= m)
        return;
    if ((apt[i][j].first == '.' and apt[i][j].second == true) or apt[i][j].first == '#')
        return;

    apt[i][j].second = true;

    navigate(i-1, j);
    navigate(i, j+1);
    navigate(i+1, j);
    navigate(i, j-1);
}

void resolve(){
    for(int i=0; i < n; i++){
        for(int j=0; j < m; j++){
            if (apt[i][j].first == '#' or (apt[i][j].first == '.' and apt[i][j].second == true)){
                continue;
            }
            rooms++;
            navigate(i, j);
        }
    }
}

int main(){
    cin >> n >> m;
    apt.resize(n, vector<pair<char, bool>>(m, {' ', false}));

    for(int i=0; i < n; i++){
        for(int j=0; j < m; j++){
            cin >> apt[i][j].first;
        }
    }

    // for(auto& linha: apt){
    //     for(auto& element: linha){
    //         cout << element.first << " ";
    //     }
    //     cout << endl;
    // }


    resolve();
    cout << rooms << endl;


    return 0;
}
