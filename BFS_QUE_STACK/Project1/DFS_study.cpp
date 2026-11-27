#if 0
#include <vector>
#include <iostream>

using namespace std;

/*
* DFS완전탐색
* 목표: 주어지는 음이 아닌 정수 배열 numbers의 모든 숫자를 순서를 바꾸지 않고
    더하거나(+) 빼서(-) 목표 숫자 target을 만드는 방법의 수를 구하는 문제
*/

int dfs(const vector<int>& numbers, int target, int index, int currentSum) {
    if (index == numbers.size()) {
        return currentSum == target;
    }

    return
        dfs(numbers, target, index + 1, currentSum + numbers[index]) +
        dfs(numbers, target, index + 1, currentSum - numbers[index]);
}

int solution(vector<int> numbers, int target) {
    return dfs(numbers, target, 0, 0);
}

int main() {
    vector<int> numbers1 = { 1, 1, 1, 1, 1 };
    int target1 = 3;

    int result1 = solution(numbers1, target1);
    cout << "테스트 1 결과: " << result1 << " (기대값: 5)" << endl;

    vector<int> numbers2 = { 4, 1, 2, 1 };
    int target2 = 4;

    int result2 = solution(numbers2, target2);
    cout << "테스트 2 결과: " << result2 << " (기대값: 2)" << endl;

    return 0;
}


#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
* 목표: 유저의 현재 피로도 k와 각 던전별 [최소 필요 피로도, 소모 피로도]가 담긴
    2차원 배열 dungeons가 주어질 때, 유저가 탐험할 수 있는 최대 던전 수
*/

int maxDungeons = 0;
vector<bool> visited;

void dfs(int currentK, int count, const vector<vector<int>>& dungeons) {
    maxDungeons = max(maxDungeons, count);

    for (int i = 0; i < dungeons.size(); i++) {
        if (!visited[i] && currentK >= dungeons[i][0]) {
            visited[i] = true;
            dfs(currentK - dungeons[i][1], count + 1, dungeons);
            visited[i] = false;
        }
    }
}

int solution(int k, vector<vector<int>> dungeons) {
    maxDungeons = 0;
    visited.assign(dungeons.size(), false); // 던전 개수만큼 false로 초기화

    dfs(k, 0, dungeons);

    return maxDungeons;
}

int main() {
    // 프로그래머스 입출력 예시
    int k = 80;
    vector<vector<int>> dungeons = {
        {80, 20}, // 0번 던전: 최소 80 필요, 20 소모
        {50, 40}, // 1번 던전: 최소 50 필요, 40 소모
        {30, 10}  // 2번 던전: 최소 30 필요, 10 소모
    };

    int result = solution(k, dungeons);

    cout << "결과: " << result << " (기대값: 3)" << endl;

    return 0;
}

#include <iostream>
#include <vector>

using namespace std;
/*
* 1번 컴퓨터가 웜 바이러스에 걸렸을 때,
네트워크 상에서 연결되어 있는 모든 컴퓨터가 바이러스에 걸리게 된다.
이때 1번 컴퓨터를 통해 웜 바이러스에 걸리게 되는 컴퓨터의 수(1번 자기 자신 제외)
*/

int bfs(int n, vector<bool>& isb, vector<vector<int>>& computers, int index) {
    int m = 0;

    for (int j = 1; j <= n; j++) {
        if (index != j && !isb[j] && computers[index][j] == 1) {
            isb[j] = true;
            m += 1 + bfs(n, isb, computers, j);
        }
    }

    return m;
}

int solution(int n, vector<vector<int>> computers) {
    int answer = 0;
    vector<bool> isb(computers.size(), false);
    isb[1] = true;
    
    answer = bfs(n, isb, computers, 1);

    return answer;
}

int main() {
    int n = 7;

    vector<vector<int>> computers = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 1, 0, 0}, // 1번: 2, 5와 연결
        {0, 1, 0, 1, 0, 1, 0, 0}, // 2번: 1, 3, 5와 연결
        {0, 0, 1, 0, 0, 0, 0, 0}, // 3번: 2와 연결
        {0, 0, 0, 0, 0, 0, 0, 1}, // 4번: 7과 연결
        {0, 1, 1, 0, 0, 0, 1, 0}, // 5번: 1, 2, 6과 연결
        {0, 0, 0, 0, 0, 1, 0, 0}, // 6번: 5와 연결
        {0, 0, 0, 0, 1, 0, 0, 0}  // 7번: 4와 연결
    };

    int result = solution(n, computers);
    cout << "감염된 컴퓨터 수: " << result << " (기대값: 4)" << endl;

    return 0;
}

#endif

/*
* 목표:
    컴퓨터의 개수 n과 연결 정보가 담긴
    2차원 인접 행렬 computers가 주어질 때,
    서로 연결되어 있는 네트워크(연결 요소, Connected Component)의
    총 개수를 구하라.

* 규칙:
    컴퓨터 A와 B가 직접 연결되어 있고,
    B와 C가 직접 연결되어 있으면 A와 C도 같은 네트워크에 속한다.

    자기 자신과의 연결(computers[i][i])은 항상 1로 표현된다.
*/

#include <iostream>
#include <vector>

using namespace std;

void bfs(int n, vector<vector<int>>& computers, vector<bool>& isb) {
    isb[n] = true;
    for (int i = 0; i < computers[n].size(); i++) {
        if (!isb[i] && computers[n][i] == 1) {
            bfs(i, computers, isb);
        }
    }
}

int solution(int n, vector<vector<int>> computers) {
    int answer = 0;
    vector<bool> isb(computers.size(), false);
    
    for (int i = 0; i < computers.size(); i++) {
        if (!isb[i]) {
            bfs(i, computers, isb);
            answer++;
        }
    }

    return answer;
}

int main() {
    // 예제 1: 3대 중 (0-1) 연결, 2번 독립 -> 총 2개 네트워크
    int n1 = 3;
    vector<vector<int>> computers1 = {
        {1, 1, 0},
        {1, 1, 0},
        {0, 0, 1}
    };
    cout << "테스트 1 결과: " << solution(n1, computers1) << " (기대값: 2)" << endl;

    // 예제 2: 3대 중 (0-1) 연결, (1-2) 연결 -> 총 1개 네트워크
    int n2 = 3;
    vector<vector<int>> computers2 = {
        {1, 1, 0},
        {1, 1, 1},
        {0, 1, 1}
    };
    cout << "테스트 2 결과: " << solution(n2, computers2) << " (기대값: 1)" << endl;

    return 0;
}