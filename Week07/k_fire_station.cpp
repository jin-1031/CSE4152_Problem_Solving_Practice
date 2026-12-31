#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;
using ll = long long;

// 한 정점에서 여러 방향의 트리를 합칠 때 필요한 두 값
struct Info {
    ll height = 0; // 현재 정점에서 가장 먼 건물까지의 거리
    ll diam = 0;   // 트리의 지름
};

Info combine(Info a, Info b) {
    // 가장 긴 경로는 한쪽에만 있거나 현재 정점을 지나 양쪽을 연결한다.
    return {max(a.height, b.height), max({a.diam, b.diam, a.height + b.height})};
}

Info extend(Info tree, ll w) {
    tree.height += w;
    tree.diam = max(tree.diam, tree.height);
    return tree;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    if (!(cin >> n >> k)) return 1;
    vector<vector<pair<int,ll>>> adj(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // 경로가 긴 경우에도 재귀 호출 없이 부모와 방문 순서를 구한다.
    vector<int> parent(n + 1), order = {1};
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (auto [v, w] : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }

    vector<Info> down(n + 1), up(n + 1);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        for (auto [v, w] : adj[u]) {
            if (parent[v] == u) down[u] = combine(down[u], extend(down[v], w));
        }
    }

    // 도로 중간에도 설치할 수 있으므로 반지름의 두 배가 지름이다.
    ll answer = down[1].diam;
    if (k == 2) {
        vector<Info> prefix;
        for (int u : order) {
            int size = adj[u].size();
            prefix.resize(size + 1);
            prefix[0] = up[u];
            for (int i = 0; i < size; i++) {
                auto [v, w] = adj[u][i];
                prefix[i+1] = prefix[i];
                if (v != parent[u])
                    prefix[i+1] = combine(prefix[i], extend(down[v], w));
            }
            Info suffix;
            for (int i = size - 1; i >= 0; i--) {
                auto [v, w] = adj[u][i];
                if (v == parent[u]) continue;
                // u-v를 끊으면 v 쪽은 down[v], u 쪽은 v를 제외한 나머지다.
                Info rest = combine(prefix[i], suffix);
                answer = min(answer, max(rest.diam, down[v].diam));
                up[v] = extend(rest, w);
                suffix = combine(suffix, extend(down[v], w));
            }
        }
    }
    cout << answer << '\n';
}
