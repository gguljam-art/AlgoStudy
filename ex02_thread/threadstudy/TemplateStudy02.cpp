#if 0

#include <iostream>
#include <string>
using namespace std;

template<typename T>
struct vector2 {
	T x;
	T y;

	vector2() : x(0), y(0) {}
	vector2(T setX, T setY) : x(setX), y(setY){}

	vector2<T> operator+(const vector2<T>& rhs) const {
		return vector2<T>(this->x + rhs.x, this->y + rhs.y);
	}
};

template<typename T>
struct transform : public vector2<T> {
	float angle;

	transform()
		: vector2<T>(0, 0), angle(0.f) {}

	transform(float setAngle, T setX, T setY)
		: vector2<T>(setX, setY), angle(setAngle) {}
	void print() {
		cout << "Angle: " << this->angle << ", X : " << this->x << ", Y: " << this->y << endl;
	}
};


int main() {
	vector2<float> v1(10, 10);
	vector2<float> v2(15, 15);

	vector2<float> resurt = v1 + v2;
	cout << "vectoradd:" << "X:" << resurt.x << ", Y: "<< resurt.y << endl;

	transform<float> trans(10, 10, 20);
	trans.print();
	return 0;
}

#endif