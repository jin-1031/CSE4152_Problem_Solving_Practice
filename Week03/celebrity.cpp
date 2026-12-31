#include <iostream>
#include <cstdlib>
using namespace std;

bool read_result() {
    int result;
    if (!(cin >> result) || (result != 0 && result != 1)) exit(1);
    return result;
}

bool ask_a_to_know_b(int a, int b) {
    cout << "? " << a << ' ' << b << endl;
    return read_result();
}

bool answer(int x) {
    cout << "! " << x << endl;
    return read_result();
}

int main() {
    int n;
    cin >> n;
    int candidate = 1, prev = 0;
    for (int i = 2; i <= n; i++) {
        if (ask_a_to_know_b(candidate, i)) {
            prev = candidate;
            candidate = i;
        }
    }

    // 후보보다 뒤의 사람을 모른다는 것과 직전 후보가 현재 후보를 안다는 것은 이미 확인했다.
    for (int i = 1; i <= n; i++) {
        if (i == candidate) continue;
        if ((i < candidate && ask_a_to_know_b(candidate, i)) ||
            (i != prev && !ask_a_to_know_b(i, candidate))) {
            answer(-1);
            return 0;
        }
    }
    answer(candidate);
}
