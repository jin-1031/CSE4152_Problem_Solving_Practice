#include <iostream>
#include <vector>
#include <algorithm>
#include "env.h"
using namespace std;

void find_connect(int N, vector<int>& connect) {
    for (int i = 0; i < N; i++) {
        if (connect[i] != -1) continue;
        for (int j = i+1; j < N; j++) {
            if (connect[j] == -1 && check_connectivity(i, j)) {
                connect[i] = j;
                connect[j] = i;
                break;
            }
        }
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> a_pair(N,-1), b_pair(N,-1), a_chain(N,-1), b_chain(N,-1);
        vector<pair<int,int>> result;

        // A에서 단자를 두 개씩 연결하고 시작점으로 쓸 단자를 남긴다.
        clean_wires();
        for (int i = 0; i < (N-1)/2; i++) {
            link_wire(2*i, 2*i+1);
            a_pair[2*i] = 2*i+1;
            a_pair[2*i+1] = 2*i;
        }
        move_to_opposite();
        clean_wires();
        find_connect(N, b_pair);
        vector<int> single;
        for (int i = 0; i < N; i++)
            if (b_pair[i] == -1) single.push_back(i);

        // B에서는 서로 다른 쌍의 끝과 시작을 이어 하나의 경로를 만든다.
        int prev = single[0];
        for (int i = 0; i < N; i++) {
            if (b_pair[i] <= i) continue;
            link_wire(prev, i);
            b_chain[prev] = i;
            b_chain[i] = prev;
            prev = b_pair[i];
        }
        move_to_opposite();
        clean_wires();
        find_connect(N, a_chain);

        int a = N-1, b = single[0];
        if (N % 2 == 0 && a_chain[N-2] != -1) a = N-2;
        // 짝수이면 경로에 속하지 않는 단자가 양쪽에 하나씩 남는다.
        if (N % 2 == 0) result.emplace_back(a == N-2 ? N-1 : N-2, single[1]);
        for (int i = 0; a != -1; i++) {
            result.emplace_back(a, b);
            a = (i % 2 == 0 ? a_chain[a] : a_pair[a]);
            b = (i % 2 == 0 ? b_chain[b] : b_pair[b]);
        }
        sort(result.begin(), result.end());
        answer(result);
    }
}
