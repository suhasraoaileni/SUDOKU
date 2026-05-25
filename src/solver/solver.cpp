#include<bits/stdc++.h>
using namespace std;

bool valid(vector<vector<int>>&board,int num,int row,int col){

    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num)
            return false;
    }

    for (int i = 0; i < 9; i++) {
        if (board[i][col] == num)
            return false;
    }

    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;

    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}

pair<int, int> find_empty(vector<vector<int>>& board) {

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0)
                return {i, j};
        }
    }

    return {-1, -1};
}

bool solve(vector<vector<int>>& board) {

    pair<int, int> empty = find_empty(board);

    if (empty.first == -1)
        return true;

    int row = empty.first;
    int col = empty.second;

    for (int num = 1; num <= 9; num++) {

        if (valid(board, num, row, col)) {

            board[row][col] = num;

            if (solve(board))
                return true;

            board[row][col] = 0;
        }
    }

    return false;
}