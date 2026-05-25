#pragma once
#include<bits/stdc++.h>

using namespace std;

bool valid(vector<vector<int>>&board,int num,int row,int col);

pair<int, int> find_empty(vector<vector<int>>& board);

bool solve(vector<vector<int>>& board);