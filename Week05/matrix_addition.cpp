#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

struct query {
    int R1, R2, C1, C2;
    double V;
};

void matrix_addition(int N, vector<vector<double>>& A, int Q, vector<query>& queries) {
    // 끝 행과 끝 열 다음에 보정값을 넣을 수 있도록 한 칸씩 더 잡는다.
    vector<vector<double>> add(N+1, vector<double>(N+1));
    for (int i = 0; i < Q; i++) {
        const query& q = queries[i];
        int r = q.R1 - 1, c = q.C1 - 1;
        add[r][c] += q.V;
        add[q.R2][c] -= q.V;
        add[r][q.C2] -= q.V;
        add[q.R2][q.C2] += q.V;
    }
    for (int i = 0; i < N; i++) {
        double row = 0;
        for (int j = 0; j < N; j++) {
            row += add[i][j];
            add[i][j] = row;
            if (i > 0) add[i][j] += add[i-1][j];
            A[i][j] += add[i][j];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N;
    vector<vector<double>> A(N, vector<double>(N));
    for (auto& row : A)
        for (double& x : row) cin >> x;
    cin >> Q;
    vector<query> queries(Q);
    for (auto& q : queries) cin >> q.R1 >> q.C1 >> q.R2 >> q.C2 >> q.V;
    matrix_addition(N, A, Q, queries);
    cout << fixed << setprecision(12);
    for (const auto& row : A) {
        for (double x : row) cout << x << ' ';
        cout << '\n';
    }
}
