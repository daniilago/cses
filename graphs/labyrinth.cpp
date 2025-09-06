#include <bits/stdc++.h>
#define endl "\n"
using namespace std;

int n, m;
vector<vector<pair<char, bool>>> maze;
vector<vector<tuple<int, int, char>>> _prev;

bool inside(int i, int j){
    return i >= 0 and i < n and j >= 0 and j < m;
}

bool resolve(pair<int, int> start, pair<int, int> end){
    queue<pair<int, int>> q;
    q.push(start);
    vector<int> dr = {1, -1, 0, 0};
    vector<int> dc = {0, 0, 1, -1};
    vector<char> move = {'D', 'U', 'R', 'L'};

    while(!q.empty()){
        pair<int, int> node = q.front(); q.pop();
        maze[node.first][node.second].second = true;

        if(node == end){
            return true;
        }

        for(int k=0; k < 4; k++){
            int i = node.first+dr[k];
            int j = node.second+dc[k];
            if(inside(i, j) and maze[i][j].second == false and maze[i][j].first != '#'){
                q.push({i, j});
                if(k == 0)
                    _prev[i][j] = {node.first, node.second, move[k]};
                else if(k == 1)
                    _prev[i][j] = {node.first, node.second, move[k]};
                else if(k == 2)
                    _prev[i][j] = {node.first, node.second, move[k]};
                else if(k == 3)
                    _prev[i][j] = {node.first, node.second, move[k]};
            }
        }
    }

    return false;
}

int main(){
    cin >> n >> m;
    maze.resize(n, vector<pair<char, bool>> (m, {' ', false}));
    _prev.resize(n, vector<tuple<int, int, char>> (m, {0, 0, ' '}));
    pair<int, int> start, end;

    for(int i=0; i < n; i++){
        for(int j=0; j < m; j++){
            cin >> maze[i][j].first;
            if(maze[i][j].first == 'A')
                start = {i, j};
            if(maze[i][j].first == 'B')
                end = {i, j};
        }
    }

    if(resolve(start, end)){
        list<char> path;
        int i = end.first; int j = end.second;

        while(true){
            path.push_back(get<2>(_prev[i][j]));
            int aux = i;
            i = get<0>(_prev[i][j]);
            j = get<1>(_prev[aux][j]);
            if(i == start.first and j == start.second)
                break;
        }

        cout << "YES" << endl;
        cout << path.size() << endl;
        path.reverse();
        for(const auto& element: path){
            cout << element;
        }
        cout << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
