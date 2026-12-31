#include <bitset>
#include <vector>
using namespace std;
using ll = long long;

vector<vector<ll>> arr;
vector<ll> start_sum;
vector<bitset<301>> bob_win;

bool need_debug() {
    return false;
}

void alice_init(ll n, ll l, ll r, const vector<vector<ll>>& v) {
    arr = v;
    start_sum.resize(n+1);
    bob_win.assign(n+1, {});
    start_sum[n] = l;
    for (int i = 0; i <= r-l; i++) bob_win[n].set(i);

    for (int i = (int)n-1; i >= 0; i--) {
        ll a = arr[i][0], b = arr[i][1], c = arr[i][2];
        // 중앙값 b를 더했을 때 범위를 벗어나면 적어도 두 선택지가 범위 밖이다.
        // 따라서 각 턴에서 확인할 합의 범위도 최대 301개다.
        start_sum[i] = start_sum[i+1] - b;
        auto second = bob_win[i+1];
        auto first = second << (b-a);
        auto third = second >> (c-b);
        // 한 장을 금지해도 밥이 이기려면 두 장 이상이 승리로 이어져야 한다.
        bob_win[i] = (first & second) | (second & third) | (first & third);
    }
}

bool is_bob_winning_sum(int turn, ll sum) {
    ll idx = sum - start_sum[turn];
    return idx >= 0 && idx <= 300 && bob_win[turn][idx];
}

bool is_alice_win() {
    return !is_bob_winning_sum(0, 0);
}

int alice_ban(int turn, ll S) {
    for (int i = 0; i < 3; i++) {
        if (is_bob_winning_sum(turn+1, S + arr[turn][i])) return i;
    }
    return 0; // 세 장 모두 밥이 지는 경우
}
