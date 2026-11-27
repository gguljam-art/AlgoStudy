#if 0
#include <iostream>

using namespace std;

template<typename T>
struct vector2 {
	T x;
	T y;
	vector2() : x(0), y(0){}
	vector2(T setX, T setY)
		: x(setX), y(setY) {}
	vector2 operator*(T scalar)const {
		return vector2(this->x * scalar, this->y * scalar);
	}
};

template<typename T>
struct transform : vector2<T> {
	float angle;
	transform(float setAng, T setX, T setY)
		: angle(setAng), vector2<T>(setX,setY){}
};

template<typename T>
struct GameObject : transform<T> {
	string name;
	GameObject (string setName, float setAngle, T setX, T setY)
		: transform<T>(setAngle, setX, setY), name(setName) {}
	void rander() {
		cout << "name: " << this->name << ", angle: " << this->angle << ", X: " << this->x << ", Y: " << this->y << endl;
	}
};

int main() {
	vector2<float> v1(10,0);
	transform<float> trans(10, 30, 30);
	GameObject object("King", 10, 30, 30);

	cout << (trans * 10).x << "," << (trans * 10).y << endl;
	
	object.x = (object * 30).x;
	object.y = (object * 30).y;
	object.rander();

	return 0;
}
#endif