#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;
int N=30;int M=20;
vector<vector<int>> board(N, vector<int>(M, -1));
int moves[4][2] = {
    {1, 0},   // right //0
    {-1, 0},  // left //1
    {0, 1},   // up //2
    {0, -1}   // down //3
};

int bfsArea(pair<int,int> start) {
    // if (board[start.first][start.second] != -1) return 0;
    int count = 0;
    queue<pair<int,int>> q;
    vector<vector<bool>> visited(N, vector<bool>(M, false));
    q.push(start);
    visited[start.first][start.second] = true;

    while (!q.empty()) {
        auto v = q.front(); q.pop();
        count++;

        for (auto &mv : moves) {
            int nx = v.first + mv[0], ny = v.second + mv[1];
            if (nx >= 0 && nx < N && ny >= 0 && ny < M &&
                !visited[nx][ny] && board[nx][ny] == -1) {
                visited[nx][ny] = true;
                q.push({nx, ny});
            }
        }
    }
    return count;
}


int evaluate(pair<int,int>myPos, pair<int,int>oppPos) {
    int myCount = bfsArea(myPos);
    int oppCount = bfsArea(oppPos);
    return myCount - oppCount;
}

int minimax(pair<int,int>myPos, pair<int,int>oppPos, int depth, bool isMaximising) {
        if (depth == 3) {
            return evaluate(myPos, oppPos);
        }
        if (isMaximising) {
            int bestVal = -1e9;
            bool moved = false;
            for (auto mv : moves) {
                int nx = myPos.first + mv[0];
                int ny = myPos.second + mv[1];
                if (nx >= 0 && nx < N && ny >= 0 && ny < M && board[nx][ny] == -1) {
                    moved = true;
                    board[nx][ny] = 1;
                    bestVal = max(bestVal, minimax({nx,ny}, oppPos, depth+1, false));
                    board[nx][ny] = -1;
                }
            }
            if (!moved) return evaluate(myPos, oppPos); // dead end
            return bestVal;
        }else {
            int bestVal = 1e9;
            bool moved = false;
            for (auto mv : moves) {
                int nx = oppPos.first + mv[0];
                int ny = oppPos.second + mv[1];
                if (nx >= 0 && nx < N && ny >= 0 && ny < M && board[nx][ny] == -1) {
                    moved = true;
                    board[nx][ny] = 2;
                    bestVal = min(bestVal, minimax(myPos, {nx,ny}, depth+1, true));
                    board[nx][ny] = -1;
                }
            }
            if (!moved) return evaluate(myPos, oppPos);
            return bestVal;
}

}
int main()
{
 // game loop
    while (1) {
        int n; // total number of players (2 to 4).
        int p; // your player number (0 to 3).
        cin >> n >> p; cin.ignore();
        vector<vector<int>>arr;
        for (int i = 0; i < n; i++) {
            int x0; // starting X coordinate of lightcycle (or -1)
            int y0; // starting Y coordinate of lightcycle (or -1)
            int x1; // starting X coordinate of lightcycle (can be the same as X0 if you play before this player)
            int y1; // starting Y coordinate of lightcycle (can be the same as Y0 if you play before this player)
            cin >> x0 >> y0 >> x1 >> y1; cin.ignore();
            arr.push_back({x0,y0,x1,y1});
        }
                
        for (int i = 0; i < n; i++) {
            if (arr[i][0] != -1 && arr[i][1] != -1)
                board[arr[i][0]][arr[i][1]] = i + 1; // previous
            if (arr[i][2] != -1 && arr[i][3] != -1)
                board[arr[i][2]][arr[i][3]] = i + 1; // current
        }


        string bestMove = "UP";
        int oppIndex = (p == 0 ? 1 : 0);
        int bestScore = -1e9;
        for (int i=0; i<4; i++) {
            int nx = arr[p][2] + moves[i][0];
            int ny = arr[p][3] + moves[i][1];
            if (nx >= 0 && nx < N && ny >= 0 && ny < M && board[nx][ny] == -1) {
                board[nx][ny] = 1;
                int score = minimax({nx,ny}, {arr[oppIndex][2], arr[oppIndex][3]}, 0, false);
                board[nx][ny] = -1;
                if (score > bestScore) {
                    bestScore = score;
                    if (i == 0) bestMove = "RIGHT";
                    if (i == 1) bestMove = "LEFT";
                    if (i == 2) bestMove = "UP";
                    if (i == 3) bestMove = "DOWN";
                }
            }
        }
        cout << bestMove << endl;
    }
}