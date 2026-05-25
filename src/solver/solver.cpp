#include<bits/stdc++.h>
using namespace std;

struct Cell {
    int row;
    int col;
    vector<int> candidates;
};

bool valid(vector<vector<int>>&board,int row,int col,int num){

    for (int i = 0; i < 9; i++) {

        if (i != col &&
            board[row][i] == num)
            return false;
    }

    for (int i = 0; i < 9; i++) {

        if (i != row &&
            board[i][col] == num)
            return false;
    }

    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;

    for (int i = boxRow;
         i < boxRow + 3;
         i++) {

        for (int j = boxCol;
             j < boxCol + 3;
             j++) {

            if ((i != row || j != col) &&
                board[i][j] == num)
                return false;
        }
    }

    return true;
}

vector<int> getCandidates(vector<vector<int>>& board,int row,int col) {

    vector<int> candidates;

    for (int num = 1; num <= 9; num++) {
        if (valid(board, row, col, num)) {
            candidates.push_back(num);
        }
    }

    return candidates;
}

vector<Cell> getEmptyCells(vector<vector<int>>& board) {

    vector<Cell> emptyCells;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                Cell cell;
                cell.row = i;
                cell.col = j;
                cell.candidates =getCandidates(board, i, j);
                emptyCells.push_back(cell);
            }
        }
    }
    return emptyCells;
}

bool propagate(vector<vector<int>>& board) {

    bool changed = true;

    while (changed) {

        changed = false;

        vector<Cell> emptyCells = getEmptyCells(board);

        for (auto& cell : emptyCells) {

            if (cell.candidates.empty())
                return false;

            if (cell.candidates.size() == 1) {

                board[cell.row][cell.col] =
                    cell.candidates[0];

                changed = true;

                break;
            }
        }
    }

    return true;
}

Cell getBestCell(vector<vector<int>>& board) {

    vector<Cell> emptyCells =
        getEmptyCells(board);

    if (emptyCells.empty()) {
        return {-1, -1, {}};
    }

    Cell bestCell = emptyCells[0];

    int minCandidates =
        bestCell.candidates.size();

    for (auto& cell : emptyCells) {

        int count = cell.candidates.size();

        if (count < minCandidates) {

            minCandidates = count;
            bestCell = cell;
        }
    }

    return bestCell;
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

    vector<vector<int>> backup = board;

    if (!propagate(board)) {

        board = backup;
        return false;
    }

    vector<Cell> emptyCells = getEmptyCells(board);

    if (emptyCells.empty())
        return true;

    Cell best = emptyCells[0];

    for (auto& cell : emptyCells) {

        if (cell.candidates.size() <
            best.candidates.size()) {

            best = cell;
        }
    }

    int row = best.row;
    int col = best.col;

    for (int num : best.candidates) {

        if (!valid(board, row, col, num))
            continue;

        vector<vector<int>> branchBoard =
            board;

        board[row][col] = num;

        if (solve(board))
            return true;

        board = branchBoard;
    }
    board = backup;

    return false;
}