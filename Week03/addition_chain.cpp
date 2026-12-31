#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

bool search_path(vector<int>& path, int n, int left) {
    if (path.back() == n) return true;
    // 한 번에 현재 최대 지수의 두 배까지만 만들 수 있다.
    if (left == 0 || (left < 31 && (1LL * path.back() << left) < n)) return false;

    vector<int> next;
    for (int i = (int)path.size() - 1; i >= 0; i--) {
        for (int j = i; j >= 0; j--) {
            long long sum = (long long)path[i] + path[j];
            if (sum <= path.back() || (left <= 31 && (sum << (left - 1)) < n)) break;
            if (sum <= n) next.push_back((int)sum);
        }
    }
    sort(next.begin(), next.end(), greater<int>());
    // 같은 경로 안에서 중복된 합만 제외한다.
    for (int i = 0; i < (int)next.size(); i++) {
        if (i > 0 && next[i] == next[i-1]) continue;
        path.push_back(next[i]);
        if (search_path(path, n, left - 1)) return true;
        path.pop_back();
    }
    return false;
}

vector<int> min_multiplications(int n) {
    vector<int> powers = {1};
    for (int depth = 0; ; depth++) {
        if (search_path(powers, n, depth)) return powers;
    }
}

int main() {
    int n;
    if (!(cin >> n) || n < 1) return 1;
    vector<int> steps = min_multiplications(n);
    cout << steps.size() - 1;
    for (int step : steps) cout << ' ' << step;
    cout << '\n';
}
