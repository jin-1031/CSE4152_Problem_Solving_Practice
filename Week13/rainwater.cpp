#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long maxWater(vector<int>& arr) {
    long long res = 0;
    int left = 0, right = (int)arr.size()-1;
    int left_max = 0, right_max = 0;
    while (left < right) {
        // 낮은 쪽부터 처리하면 반대편에 물을 가둘 벽이 남아 있다.
        if (arr[left] < arr[right]) {
            left_max = max(left_max, arr[left]);
            res += left_max - arr[left];
            left++;
        } else {
            right_max = max(right_max, arr[right]);
            res += right_max - arr[right];
            right--;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int B;
        cin >> B;
        vector<int> arr(B);
        for (int i = 0; i < B; i++) cin >> arr[i];
        cout << maxWater(arr) << '\n';
    }
}
