#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;
using ll = long long;
const ll w = 10000000;

ll ask(ll y, ll x) {
    cout << "? " << y << ' ' << x << endl;
    ll ret;
    if (!(cin >> ret) || ret < 0) exit(1);
    return ret;
}

bool find_ball(int count) {
    vector<ll> d(count+1);
    // 같은 직선에서 공의 수보다 한 번 더 물으면 같은 공까지의 거리가 두 번 이상 나온다.
    for (int i = 0; i <= count; i++) {
        d[i] = ask(0, i);
        if (d[i] == 0) return true;
    }
    for (ll i = 0; i < count; i++) {
        for (ll j = i+1; j <= count; j++) {
            // 두 제곱 거리의 차에서 y항을 없앤다.
            ll num = d[i] - d[j] + j*j - i*i;
            if (num % (2*(j-i)) != 0) continue;
            ll x = num / (2*(j-i));
            if (x < 0 || x >= w) continue;
            ll y2 = d[i] - (x-i)*(x-i);
            if (y2 < 0) continue;
            ll y = llround(sqrt((double)y2));
            if (y >= w || y*y != y2) continue;

            bool valid = true;
            for (int k = 0; k <= count; k++) {
                if (y2 + (x-k)*(x-k) < d[k]) valid = false;
            }
            if (valid && ask(y, x) == 0) return true;
        }
    }
    return false;
}

int main() {
    int N;
    cin >> N;
    for (int i = N; i > 0; i--) {
        if (!find_ball(i)) return 1;
    }
}
