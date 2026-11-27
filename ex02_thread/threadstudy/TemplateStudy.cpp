#if 0

#include <iostream>
#include <string>

using namespace std;

template <typename T>
struct Vector2 {
	T x;
	T y;
	Vector2() : x(0), y(0) {}
	Vector2(T x, T y) : x(x), y(y) {}
	Vector2<T> operator+(const Vector2<T>& rhs) const{
        return Vector2<T>(
            this->x + rhs.x,
            this->y + rhs.y
        );
	}
};

// 2. [요구사항 2] Vector2D<T>를 상속받는 Entity 구조체 템플릿을 작성하세요.
// - 부모로부터 x, y(위치)를 상속받습니다.
// - 추가 멤버 변수: string name
// - 생성자: name, x, y를 받아 부모 생성자를 초기화 목록에서 호출
template <typename T>
struct Entity : Vector2<T> {
    string name;

    Entity(const string& n, T initX, T initY){
        // [TODO 2] 부모 생성자(Vector2D<T>)를 호출하고 name을 초기화하세요.
        this->x = initX;
        this->y = initY;
        this->name = n;
    }

    void print() const {
        // [TODO 3] name과 함께 부모의 x, y 좌표를 출력하세요. (힌트: this-> 사용)
        cout << this->name << ", x:" << this->x << ", y:" << this->y << endl;
    }
};

int main() {
    // 1. float 기반의 벡터 덧셈 테스트
    Vector2<float> move1(10.5f, 20.0f);
    Vector2<float> move2(5.5f, -5.0f);
    Vector2<float> totalMove = move1 + move2;

    cout << "Total Move: (" << totalMove.x << ", " << totalMove.y << ")\n";
    // 예상 출력: Total Move: (16, 15)

    // 2. int 기반의 Entity 생성 및 상속 확인 테스트
    Entity<int> player("Player_Warrior", 100, 200);
    player.print();
    // 예상 출력: [Entity: Player_Warrior] Position: (100, 200)

    return 0;
}
#endif