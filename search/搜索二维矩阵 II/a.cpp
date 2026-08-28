#include <algorithm>
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();
        for(int x = 0, y = n - 1; x < m && y >= 0;)
        {
            if(matrix[y][x] > target) y--;
            else if(matrix[y][x] < target) x++;
            else return true;
        }
        return false;
    }
};