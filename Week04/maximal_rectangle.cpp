#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int max_area(const vector<int>& height) {
    stack<int> s;
    int n = height.size(), area = 0;
    // 오른쪽 끝에 높이 0인 막대가 있다고 보고 남은 막대까지 처리한다.
    for (int i = 0; i <= n; i++) {
        int cur = (i == n ? 0 : height[i]);
        while (!s.empty() && height[s.top()] > cur) {
            int h = height[s.top()];
            s.pop();
            int w = s.empty() ? i : i - s.top() - 1;
            area = max(area, h * w);
        }
        if (i < n) s.push(i);
    }
    return area;
}

int maximalRectangle(const vector<vector<int>>& mat) {
    if (mat.empty()) return 0;
    vector<int> height(mat[0].size(), 0);
    int area = 0;
    for (const auto& row : mat) {
        // 현재 행을 밑변으로 하는 히스토그램을 만든다.
        for (int j = 0; j < (int)row.size(); j++)
            height[j] = row[j] ? height[j] + 1 : 0;
        area = max(area, max_area(height));
    }
    return area;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> mat(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> mat[i][j];
    cout << maximalRectangle(mat) << '\n';
}
