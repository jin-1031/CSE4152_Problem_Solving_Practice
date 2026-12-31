#pragma once
#include <cassert>
#include <iostream>
#include <vector>
#include <utility>

// 로컬 테스트용이다. 각 케이스의 N 다음에 순열 길이와 A에서 B로 가는 순열을 입력한다.
// 현재 건물의 점퍼를 모두 제거한 뒤 반대편의 쌍을 조회하는 경우만 지원한다.
namespace mock {
    inline int moves = 0;
    inline std::vector<int> p, inv, wire[2];
}

inline void clean_wires() {
    using namespace mock;
    if (p.empty()) {
        int n;
        std::cin >> n; // 모의 환경 초기화용 순열 길이
        p.resize(n);
        inv.resize(n);
        for (int i = 0; i < n; i++) {
            std::cin >> p[i];
            inv[p[i]] = i;
        }
    }
    wire[moves%2].assign(p.size(), -1);
}

inline void link_wire(int a, int b) {
    auto& jumps = mock::wire[mock::moves%2];
    assert(a != b && jumps.at(a) == -1 && jumps.at(b) == -1);
    jumps[a] = b;
    jumps[b] = a;
}

inline void move_to_opposite() {
    mock::moves++;
    assert(mock::moves <= 2);
}

inline bool check_connectivity(int i, int j) {
    using namespace mock;
    int side = moves%2;
    auto& map_to_other = side ? inv : p;
    assert(wire[side].at(i) == -1 && wire[side].at(j) == -1);
    return wire[1-side].at(map_to_other[i]) == map_to_other[j];
}

inline void answer(const std::vector<std::pair<int,int>>& result) {
    using namespace mock;
    assert(moves == 2 && p.size() == result.size());
    for (int i = 0; i < (int)p.size(); i++)
        assert(result[i].first == i && result[i].second == p[i]);
    p.clear();
    moves = 0;
}
