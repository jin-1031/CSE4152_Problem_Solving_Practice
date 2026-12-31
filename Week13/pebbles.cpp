#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> pebbles(int N, int K, string S) {
    vector<int> ans;
    int left = 0, best_l = 0, max_len = 0, white_count = 0;
    for (int i = 0; i < N; i++) {
        if (S[i] == 'W') white_count++;
        // 교체할 수 있는 흰 자갈의 수를 넘으면 왼쪽부터 줄인다.
        while (white_count > K) {
            if (S[left] == 'W') white_count--;
            left++;
        }
        if (i-left+1 > max_len) {
            max_len = i-left+1;
            best_l = left;
        }
    }
    for (int i = best_l; i < best_l + max_len; i++)
        if (S[i] == 'W') ans.push_back(i);
    return ans;
}

int main() {
    int N, K;
    string S;
    cin >> N >> K >> S;
    vector<int> ans = pebbles(N, K, S);
    cout << ans.size() << '\n';
    for (int x : ans) cout << x+1 << ' ';
    cout << '\n';
}
