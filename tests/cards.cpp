#include <cassert>
#include <random>
#include <algorithm>
#include "../Week05/alice.cpp"

bool brute(const vector<vector<ll>>& v, ll l, ll r, int turn, ll sum) {
    if (turn == (int)v.size()) return l <= sum && sum <= r;
    bool win[3];
    for (int i = 0; i < 3; i++)
        win[i] = brute(v, l, r, turn+1, sum + v[turn][i]);
    // 가능한 세 가지 금지에 대해 남는 두 선택지를 직접 확인한다.
    bool forced = true;
    for (int ban = 0; ban < 3; ban++)
        if (!win[(ban+1)%3] && !win[(ban+2)%3]) forced = false;
    if (!forced) {
        int ban = alice_ban(turn, sum);
        assert(0 <= ban && ban < 3);
        for (int i = 0; i < 3; i++)
            if (i != ban) assert(!win[i]);
    }
    return forced;
}

int main() {
    mt19937 rng(4152);
    for (int t = 0; t < 1000; t++) {
        int n = 1 + rng()%7;
        vector<vector<ll>> v(n, vector<ll>(3));
        for (auto& row : v) {
            for (ll& x : row) x = int(rng()%21)-10;
            sort(row.begin(), row.end());
        }
        ll l = int(rng()%41)-20, r = l + rng()%21;
        alice_init(n, l, r, v);
        assert(is_alice_win() != brute(v, l, r, 0, 0));
    }
    alice_init(40000, -150, 150, vector<vector<ll>>(40000, {-1000000000, 0, 1000000000}));
    assert(is_alice_win());
}
