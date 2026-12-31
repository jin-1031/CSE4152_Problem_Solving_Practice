#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>

using namespace std;
using Mask = uint64_t;

vector<int> solve(int n, const vector<vector<int>>& adj, const vector<int>& d) {
    vector<vector<int>> level(n);
    vector<int> bound = d, red, result;

    // bound[u]: 정답까지의 거리가 적어도 이 값 이상이어야 한다.
    for (int i = 1; i <= n; i++) {
        if (d[i] >= n) return {};
        if (d[i] < 0) continue;
        level[d[i]].push_back(i);
        red.push_back(i);
    }
    if (red.empty()) {
        for (int i = 1; i <= n; i++) result.push_back(i);
        return result;
    }

    // 큰 거리부터 처리한다. 한 칸 이동할 때마다 하한이 1 감소한다.
    for (int h = n - 1; h > 0; h--) {
        for (int u : level[h]) {
            if (bound[u] != h) continue;
            for (int v : adj[u]) {
                if (bound[v] >= h - 1) continue;
                if (d[v] >= 0) return {}; // 요구 거리보다 하한이 커져 모순
                bound[v] = h - 1;
                level[h - 1].push_back(v);
            }
        }
    }

    // 정답까지의 최단 경로에서는 하한이 정확히 1씩 줄어든다.
    // 따라서 하한이 0인 정점 중 모든 빨간 정점에서 내려올 수 있는 곳만 남긴다.
    for (int i = 1; i <= n; i++) {
        if (bound[i] == 0) result.push_back(i);
    }
    vector<int> order;
    vector<vector<int>> down(n + 1);
    for (int h = n - 1; h > 0; h--) {
        for (int u : level[h]) {
            if (bound[u] != h) continue;
            order.push_back(u);
            for (int v : adj[u]) {
                if (bound[v] == h - 1) down[u].push_back(v);
            }
        }
    }

    // 빨간 정점 또는 후보 중 수가 적은 쪽을 64개씩 묶는다.
    vector<Mask> reach(n + 1);
    if (red.size() <= result.size()) {
        for (size_t i = 0; i < red.size() && !result.empty(); i += 64) {
            fill(reach.begin(), reach.end(), 0);
            size_t len = min<size_t>(64, red.size() - i);
            for (size_t j = 0; j < len; j++) reach[red[i+j]] = Mask{1} << j;
            for (int u : order) {
                if (!reach[u]) continue;
                for (int v : down[u]) reach[v] |= reach[u];
            }
            Mask all = ~Mask{0} >> (64 - len);
            result.erase(remove_if(result.begin(), result.end(),
                [&](int v) { return reach[v] != all; }), result.end());
        }
        return result;
    }

    vector<int> answer;
    reverse(order.begin(), order.end());
    for (size_t i = 0; i < result.size(); i += 64) {
        fill(reach.begin(), reach.end(), 0);
        size_t len = min<size_t>(64, result.size() - i);
        for (size_t j = 0; j < len; j++) reach[result[i+j]] = Mask{1} << j;
        for (int u : order) {
            for (int v : down[u]) reach[u] |= reach[v];
        }
        Mask valid = ~Mask{0};
        for (int u : red) valid &= reach[u];
        for (size_t j = 0; j < len; j++) {
            if (valid & (Mask{1} << j)) answer.push_back(result[i+j]);
        }
    }
    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 1;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> d(n + 1);
    for (int i = 1; i <= n; i++) cin >> d[i];
    vector<int> result = solve(n, adj, d);
    cout << result.size() << '\n';
    for (int v : result) cout << v << ' ';
    if (!result.empty()) cout << '\n';
}
