#include<bits/stdc++.h>
using namespace std;

void inputBoard(vector<vector<int>>&board){
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            cin >> board[i][j];
        }
    }
}

void printBoard(vector<vector<int>>&board){
    for(int i=0;i<9;i++) {
        for(int j=0;j<9;j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}