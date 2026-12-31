#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long sum = 0, max_num = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        // 빈 구간을 선택할 수 있으므로 음수인 합은 다음 칸에 넘기지 않는다.
        sum = max(0LL, sum + x);
        max_num = max(max_num, sum);
    }
    cout << max_num << '\n';
}
