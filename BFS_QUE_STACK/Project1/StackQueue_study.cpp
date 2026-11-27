#include <string>
#include <iostream>
#include <vector>
#include <stack>
#include <queue>

using namespace std;

#if 0
/*
* 목표
    '(' 또는 ')'로만 이루어진 문자열 s가 주어졌을 때,
    괄호가 바르게 짝지어졌으면 true, 아니면 false를 반환

* 규칙
    '(' 문자로 열렸으면 반드시 짝지어서 ')' 문자로 닫혀야 함.
*/
bool solution(string s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(') st.push(c);
        else {
            if (st.empty()) return false;
            st.pop();
        }
    }

    return st.empty();
}

/*
* 목표 :
    알파벳 소문자로 이루어진 문자열 s에서
    같은 알파벳이 2개 붙어 있는 짝을 찾아 제거하고,
    앞뒤 문자열을 이어 붙이는 과정을 반복해 문자열을
    모두 제거할 수 있다면 1, 없다면 0을 반환
* 예시 (s = "baabaa"):
    b aa baa -> bbaa -> bb aa -> aa -> aa -> "" (모두 제거 성공 -> 1)
    cdcd -> 인접한 같은 문자가 없어 제거 불가 -> 0
*/

int solution(string s) {
    int answer = -1;
    stack<char> st;

    for (char c : s) {
        if (st.empty() || st.top() != c) {
            st.push(c);
        }
        else if (st.top() == c) {
            st.pop();
        }
    }

    return st.empty();
}
#endif

#if 0
/*
* 목표:
    초 단위로 기록된 주식가격이 담긴 배열 prices가 매개변수로 주어질 때,
    각 시점의 가격이 떨어지지 않은 기간은 몇 초인지를 담은 배열을 반환하는 문제.
* 예시 (prices = [1, 2, 3, 2, 3]):
    0초 (가격 1): 끝까지 1보다 떨어지지 않음 -> 4초
    1초 (가격 2): 끝까지 2보다 떨어지지 않음 -> 3초
    2초 (가격 3): 1초 뒤인 3초 시점에 가격 2로 떨어짐 -> 1초
    3초 (가격 2): 끝까지 2보다 떨어지지 않음 -> 1초
    4초 (가격 3): 마지막 시점이므로 이후 시간 없음 -> 0초
    결과: [4, 3, 1, 1, 0]
*/
vector<int> solution(vector<int> prices) {
    int n = prices.size();
    vector<int> answer(n);

    stack<int> timer;

    for (int i = 0; i < n; i++) {
        while (!timer.empty() && prices[timer.top()] > prices[i]) {
            int m = timer.top();
            timer.pop();
            answer[m]=(i - m);
        }
        timer.push(i);
    }

    while (!timer.empty()) {
        int m = timer.top();
        timer.pop();

        answer[m]=(n - m - 1);
    }

    return answer;
}

int main() {
    vector<int> prices = { 1, 2, 3, 2, 3 };
    vector<int> expected = { 4, 3, 1, 1, 0 };

    vector<int> result = solution(prices);

    cout << "결과: ";
    for (int x : result) cout << x << " ";
    cout << endl;

    cout << "기대: ";
    for (int x : expected) cout << x << " ";
    cout << endl;

    return 0;
}
#endif

#if 0
/*
* 목표:
    1번부터 N번까지 번호가 붙은 카드가 위에서부터 순서대로 쌓여 있을 때,
    아래 두 동작을 카드가 1장 남을 때까지 반복하여
    제일 마지막에 남게 되는 카드 번호를 반환

    1. 제일 위에 있는 카드를 바닥에 버린다.
    2. 그다음 제일 위에 있는 카드를 제일 아래에 있는 카드 밑으로 옮긴다.

* 예시 (N = 6):
    초기 상태 [1, 2, 3, 4, 5, 6]
    1 버리고 2 뒤로 이동 -> [3, 4, 5, 6, 2]
    3 버리고 4 뒤로 이동 -> [5, 6, 2, 4]
    5 버리고 6 뒤로 이동 -> [2, 4, 6]
    2 버리고 4 뒤로 이동 -> [6, 4]
    6 버리고 4 뒤로 이동 -> [4] -> 최종 결과: 4
*/
int solve(int n) {
    queue<int> q;

    for (int i = 1; i <= n; i++) {
        q.push(i);
    }

    while (q.size() > 1) {
        
        cout << endl;
        q.pop();

        int n = q.front();
        q.pop();
        q.push(n);
        
    }

    int m = q.front();
    return m;
}

int main() {
    cout << solve(6) << endl; // 기대 결과: 4
    return 0;
}
#endif

//요세푸스
/*
* 목표:
    1번부터 N번까지 N명의 사람이 원을 이루며 앉아 있고 양의 정수 K가 주어질 때,
    순서대로 K번째 사람을 제거하는 과정을 N명이 모두 제거될 때까지 반복하여
    제거되는 사람들의 순열(요세푸스 순열)을 구하여라.
* 예시 (N = 7, K = 3) :
    초기 원형: [1, 2, 3, 4, 5, 6, 7]
    1, 2 건너뛰고 3 제거 -> [4, 5, 6, 7, 1, 2]
    4, 5 건너뛰고 6 제거 -> [7, 1, 2, 4, 5]
    7, 1 건너뛰고 2 제거 -> [4, 5, 7, 1]
    4, 5 건너뛰고 7 제거 -> [1, 4, 5]
    1, 4 건너뛰고 5 제거 -> [1, 4]
    1, 4 건너뛰고 1 제거 -> [4]
    마지막 4 제거 -> 요세푸스 순열: <3, 6, 2, 7, 5, 1, 4>
*/

using namespace std;

vector<int> josephus(int n, int k) {
    vector<int> result;
    queue<int> q;

    for (int i = 1; i <= n; i++){
        q.push(i);
    }

    while (!q.empty()) {
        for (int i = 0; i < k-1; i++) {
            int n = q.front();
            q.pop();

            q.push(n);
        }

        int m = q.front();
        q.pop();
        result.push_back(m);
    }
    
    return result;
}

int main() {
    vector<int> ans = josephus(7, 3);

    for (int num : ans) {
        cout << num << " ";
    }
    cout << endl; // 기대 결과: 3 6 2 7 5 1 4

    return 0;
}