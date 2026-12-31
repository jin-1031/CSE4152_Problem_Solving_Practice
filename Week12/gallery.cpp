#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> adj;

int solve(int G) {
    int answer = 0;
    vector<int> parent(G, -1), state(G), order;
    for (int i = 0; i < G; i++) {
        if (parent[i] != -1) continue;
        parent[i] = i;
        order.push_back(i);
        // 연결 요소마다 부모를 먼저 기록한다.
        for (int j = (int)order.size()-1; j < (int)order.size(); j++) {
            int u = order[j];
            for (int v : adj[u]) {
                if (parent[v] != -1) continue;
                parent[v] = u;
                order.push_back(v);
            }
        }
    }

    // 0은 미감시, 1은 감시 중, 2는 카메라 설치 상태다.
    for (int i = G-1; i >= 0; i--) {
        int u = order[i];
        for (int v : adj[u]) {
            if (parent[v] != u) continue;
            if (state[v] == 0) {
                state[u] = 2;
                break;
            }
            if (state[v] == 2) state[u] = 1;
        }
        // 루트는 부모에 카메라를 달 수 없으므로 직접 처리한다.
        if (parent[u] == u && state[u] == 0) state[u] = 2;
        if (state[u] == 2) answer++;
    }
    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int G, H;
        cin >> G >> H;
        adj.assign(G, {});
        for (int i = 0; i < H; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        cout << solve(G) << '\n';
    }
}
