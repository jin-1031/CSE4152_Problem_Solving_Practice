#include <iostream>
using namespace std;

int min_steps(int n) {
    int step = 0;
    // 개수를 i배로 늘리려면 전체 복사 1회와 붙여넣기 i-1회가 필요하다.
    for (int i = 2; i <= n / i; i++) {
        while (n % i == 0) {
            step += i;
            n /= i;
        }
    }
    if (n > 1) step += n;
    return step;
}

int main() {
    int n;
    cin >> n;
    cout << min_steps(n) << '\n';
}
