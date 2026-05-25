#include<bits/stdc++.h>
#include "solver/solver.hpp"
#include "board/board.hpp"

using namespace std;

int main(){
    vector<vector<int>>board(9,vector<int>(9));

    cout << "Enter Sudoku Board:\n";

    inputBoard(board);

    if (solve(board)){
        cout << "Solved Sudoku:\n";
        printBoard(board);
    }
    else cout << "No solution exists\n";

    return 0;
}