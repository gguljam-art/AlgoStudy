#include <iostream>

using namespace std;

int main() {
    //random_device rd;
    //mt19937 gen(rd());
    //uniform_int_distribution<int> dis(0, 99);

    //cout << "=== 3. 거름망(dis)의 설정값 확인 ===" << endl;
    //cout << "거름망 최소값(a): " << dis.a() << endl;
    //cout << "거름망 최대값(b): " << dis.b() << endl;
    //cout << endl;

    /*
    과수원이 있다.
    배, 사과, 오렌지를 키우고 있는데, 하루에 생산되는 양이
    각각 5, 7, 5개.


    1. 과수원에서 하루에 생산되는 과일의 총 갯수를 출력
    2. 시간당 전체 과일의 평균 생산 갯수
    단. 과일의 갯수를 담는 변수는 int, 평균을 계산할 변수는 float
    */
    /*
    srand(static_cast<unsigned int>(time(nullptr)));
    int bea = rand() % 20;
    int apple = rand() % 20;
    int orang = rand() % 20;

    int sum = bea + apple + orang;
    float avg = (float)sum / 3;

    cout << "배: " << bea << endl;
    cout << "사과: " << apple << endl;
    cout << "오렌지: " << orang << endl;
    cout << "총 생산량: " << sum << endl;
    cout << "평균 생산량: " << avg << endl;
    */

    /*
    변수 age에 나이를 대입하고 30이상이면
    드실만큼 드셨군요를, 그렇지 않으면 조금더 드셔도 되요를
    출력하는 if문을 구현
     */

    srand(static_cast<unsigned int>(time(nullptr)));
    int age = rand() % 60;
    cout << "당신의 나이는 : " << age << "입니다." << endl;
    if (age >= 30)
        cout << "드실만큼 드셨군요.";
    else
        cout << "조금 더 드셔도 돼요.";
    
    return 0;
}