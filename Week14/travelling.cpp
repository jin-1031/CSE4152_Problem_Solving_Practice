#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;
using ll = long long;
const ll INF = numeric_limits<ll>::max()/2;

ll travelling(int N, vector<vector<int>>& cost_graph) {
    if (N <= 1) return 0;
    // 출발점은 항상 방문한 상태이므로 1번부터 N-1번까지만 비트로 관리한다.
    int full = (1 << (N-1)) - 1;
    vector<vector<ll>> dp(N, vector<ll>(full+1, -1));
    auto solve = [&](auto& self, int current, int mask) -> ll {
        if (mask == full) return cost_graph[current][0] ? cost_graph[current][0] : INF;
        ll& result = dp[current][mask];
        if (result != -1) return result;
        result = INF;
        for (int i = 1; i < N; i++) {
            int bit = 1 << (i-1);
            if ((mask & bit) || !cost_graph[current][i]) continue;
            ll rest = self(self, i, mask | bit);
            if (rest != INF) result = min(result, cost_graph[current][i] + rest);
        }
        return result;
    };
    ll answer = solve(solve, 0, 0);
    // 순회가 불가능한 경우 기존 코드의 출력값을 유지한다.
    return answer == INF ? 100000000 : answer;
}

int main() {
    int N;
    cin >> N;
    vector<vector<int>> cost_graph(N, vector<int>(N));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) cin >> cost_graph[i][j];
    cout << travelling(N, cost_graph) << '\n';
}
