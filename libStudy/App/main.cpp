#include <iostream>
#include <Windows.h>

using namespace std;

typedef int (*mul)(int, int);

int add(int a, int b);

int main() {
	cout << add(10, 20) << endl;

	HMODULE hDll = LoadLibraryA("dll/CruxDll.dll");

	if (hDll == nullptr) {
		cout << "DLL 로드실패" << endl;
		return 1;
	}

	mul pMul = (mul)GetProcAddress(hDll, "mul");

	if (pMul != nullptr) {
		cout << "결과:" << pMul(10, 20) << endl;
	}

	FreeLibrary(hDll);

	return 0;
}