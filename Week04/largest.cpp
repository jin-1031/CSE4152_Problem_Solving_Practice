#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <algorithm>
using namespace std;

vector<int> findNLargestElements(const vector<vector<int>>& matrix, int n) {
    priority_queue<int, vector<int>, greater<int>> heap;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // 상위 n개 중 가장 작은 값보다 큰 경우에만 교체한다.
            if ((int)heap.size() < n) heap.push(matrix[i][j]);
            else if (matrix[i][j] > heap.top()) {
                heap.pop();
                heap.push(matrix[i][j]);
            }
        }
    }
    vector<int> result;
    while (!heap.empty()) {
        result.push_back(heap.top());
        heap.pop();
    }
    reverse(result.begin(), result.end());
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> M(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> M[i][j];
    for (int x : findNLargestElements(M, n)) cout << x << '\n';
}
