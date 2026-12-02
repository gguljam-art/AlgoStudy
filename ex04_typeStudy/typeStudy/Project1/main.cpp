#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <set>
#include <numeric>

using namespace std;

int sumRecursive(int n) {
    if (n == 1 || n == 0) {
        return n;
    }

    return n + sumRecursive(n - 1);
};

int main() {
    // 1. stack<char>를 사용해 문자열 s = "dlroW olleH" 를 뒤집어 출력하세요.
    string s = "dlroW olleH";

    stack<char> rs;

    for (char& c : s) {
        rs.push(c);
    }

    while (!rs.empty()) {
        cout << rs.top();
        rs.pop();
    }

    cout << endl;

    // 2. vector<int> nums = { 4, 2, 2, 8, 4, 1, 8 }; 에서
    //    set<int>를 이용해 중복을 제거하고 오름차순으로 모든 원소를 출력하세요.

    vector<int> nums = { 4, 2, 2, 8, 4, 1, 8 };
    set<int> resNums;

    for (int num : nums) {
        resNums.insert(num);
    }

    for (int num : resNums) {
        cout << num << endl;
    }

    // 3. 재귀(DFS) 함수를 직접 작성해 1부터 5까지의 합(15)을 구해 출력하세요.
    //    (함수명: int sumRecursive(int n))

    int sum = sumRecursive(5);

    cout << sum << endl;

    return 0;
}