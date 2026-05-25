#pragma once
#include<bits/stdc++.h>

using namespace std;

struct Cell {
    int row;
    int col;
    vector<int> candidates;
};

bool valid(vector<vector<int>>&board,int num,int row,int col);

vector<int> getCandidates(vector<vector<int>>& board,int row,int col);

vector<Cell> getEmptyCells(vector<vector<int>>& board);

bool propagate(vector<vector<int>>& board);

Cell getBestCell(vector<vector<int>>& board);

pair<int, int> find_empty(vector<vector<int>>& board);

bool solve(vector<vector<int>>& board);