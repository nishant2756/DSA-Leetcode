class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        vector<int> result;
        int top = 0, bottom = matrix.size() - 1;
        int left = 0, right = matrix[0].size() - 1;

        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; c++)      // left to right
                result.push_back(matrix[top][c]);
            top++;

            for (int r = top; r <= bottom; r++)      // top to bottom
                result.push_back(matrix[r][right]);
            right--;

            if (top <= bottom) {                     // right to left
                for (int c = right; c >= left; c--)
                    result.push_back(matrix[bottom][c]);
                bottom--;
            }

            if (left <= right) {                     // bottom to top
                for (int r = bottom; r >= top; r--)
                    result.push_back(matrix[r][left]);
                left++;
            }
        }
        return result;
    }
};