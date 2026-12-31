#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool compare_meetings(const pair<int,int>& a, const pair<int,int>& b) {
    // 종료 시각이 같으면 길이가 0인 회의를 뒤에 놓는다.
    if (a.second != b.second) return a.second < b.second;
    return a.first < b.first;
}

vector<pair<int,int>> salesman(int N, vector<pair<int,int>> meetings) {
    vector<pair<int,int>> answer;
    sort(meetings.begin(), meetings.end(), compare_meetings);
    for (int i = 0; i < N; i++) {
        if (answer.empty() || meetings[i].first >= answer.back().second)
            answer.push_back(meetings[i]);
    }
    return answer;
}

int main() {
    int N;
    cin >> N;
    vector<pair<int,int>> meetings(N);
    for (auto& meeting : meetings) cin >> meeting.first >> meeting.second;
    for (auto meeting : salesman(N, meetings))
        cout << meeting.first << ' ' << meeting.second << ' ';
    cout << '\n';
}
