#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

//기본 thread 사용법
//int main() {
//	int n = 0;
//	while (n < 10) {
//		this_thread::sleep_for(chrono::milliseconds(1000));
//		cout << "thread:" << n << endl;
//		n++;
//	}
//	return 0;
//}

//int n = 0;
//int main() {
//	thread t([]() {
//			while (n < 10) {
//				this_thread::sleep_for(chrono::milliseconds(1000));
//				cout << "thread:" << n << endl;
//				n++;
//			}
//		}
//	);
//	t.join();
//	return 0;
//}

//int main() {
//	int n = 0;
//	thread t([&n]() { //지역변수로 사용시 n의 주소값을 []에 전달해야함
//		while (n < 10) {
//			this_thread::sleep_for(chrono::milliseconds(1000));
//			cout << "thread:" << n << endl;
//			n++;
//		}
//		}
//	);
//	t.join();
//	return 0;
//}
//
//void threadFunction(int& n) {
//	while (n < 10) {
//		this_thread::sleep_for(chrono::milliseconds(1000));
//		cout << "thread:" << n << endl;
//		n++;
//	}
//}
//
//int main() {
//	int n = 0;
//	thread t(threadFunction, ref(n)); //참조로 전달해야함
//	t.join();
//	return 0;
//}

// 스레드 간 신호를 주고받을 플래그



bool ready = false;

// 데이터를 준비하는 스레드
void producer() {
    cout << "[Producer] 데이터 준비 중...\n";
    this_thread::sleep_for(chrono::milliseconds(1000)); // 1초 소요
    ready = true;
    cout << "[Producer] 준비 완료!\n";
}

// 준비가 끝날 때까지 대기하는 스레드
void consumer() {
    cout << "[Consumer] 대기 시작...\n";

    while (!ready) {
        // CPU를 100% 태우며 무한 회전하지 않고, 
        // 준비가 안 끝났으면 다른 스레드에 실행 기회를 양보합니다.
        this_thread::yield();
    }

    cout << "[Consumer] 신호를 받았습니다! 다음 작업 진행.\n";
}

//int main() {
//    thread t1(consumer);
//    thread t2(producer);
//
//    t1.join();
//    t2.join();
//
//    return 0;
//}