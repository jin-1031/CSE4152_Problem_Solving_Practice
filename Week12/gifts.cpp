#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

string Gifts(const string& d_const, int n, int m) {
    string d = d_const;
    sort(d.begin(), d.end());
    d.erase(unique(d.begin(), d.end()), d.end());

    // n 미만이면 값 자체를, n 이상이면 n + 나머지를 상태로 쓴다.
    int target = n + m;
    vector<int> parent(2*n, -1);
    vector<char> digit(2*n);
    queue<int> q;
    q.push(0);
    parent[0] = 0; // 맨 앞에 0을 붙이는 경우도 제외된다.
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (char c : d) {
            long long val = 10LL * cur + (c-'0');
            int next = val < n ? val : n + val % n;
            if (parent[next] != -1) continue;
            parent[next] = cur;
            digit[next] = c;
            if (next == target) {
                string result;
                for (int i = next; i != 0; i = parent[i]) result += digit[i];
                reverse(result.begin(), result.end());
                return result;
            }
            q.push(next);
        }
    }
    return "IMPOSSIBLE";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string d;
        int n, m;
        cin >> d >> n >> m;
        cout << Gifts(d, n, m) << '\n';
    }
}
