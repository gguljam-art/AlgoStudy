#if 0
#include <iostream>
#include <Windows.h>

using namespace std;

int rectX = 50;
int rectY = 50;

LRESULT CALLBACK WndProc(HWND wnd, UINT eventType, WPARAM param1, LPARAM param2) {
	switch (eventType) {
		case WM_LBUTTONDOWN: {
			// 1. 마우스 클릭 좌표 분리 (우리가 배운 비트 연산!)
			DWORD packedCoords = (DWORD)param2;
			rectX = (int)(packedCoords & 0xFFFF);
			rectY = (int)((packedCoords >> 16) & 0xFFFF);

			cout << "[마우스 클릭] 새 좌표로 갱신: (" << rectX << ", " << rectY << ")\n";

			// 2. OS에게 "창 화면이 무효화(Invalid)되었으니 WM_PAINT를 다시 실행해!"라고 요청
			InvalidateRect(wnd, NULL, TRUE);
			return 0;
		}
		case WM_PAINT: {
			PAINTSTRUCT ps;
			//글자와 사각형 그리기
			HDC hdc = BeginPaint(wnd, &ps);
			//그리기작업
			Rectangle(hdc, 0, 0, 200, 200);
			const wchar_t* text = L"Hello HDC";
			TextOut(hdc, 60, 80, text, (int)wcslen(text));
			
			EndPaint(wnd, &ps);
			return 0;
		}
		case WM_DESTROY: {
			PostQuitMessage(0);
			return 0;
		}
	}
	return DefWindowProc(wnd, eventType, param1, param2);
}

int main() {
	HINSTANCE hInstance = GetModuleHandle(NULL);

	WNDCLASS wc = {};
	wc.lpfnWndProc		= WndProc;
	wc.lpszClassName	= L"TEST";
	wc.hInstance		= hInstance;
	wc.hbrBackground	= (HBRUSH)GetStockObject(WHITE_BRUSH);
	RegisterClass(&wc);

	HWND hWnd = CreateWindowEx(
		0, L"TEST", L"WINDTEST", WS_OVERLAPPEDWINDOW,
		100,100,500,500,
		NULL, NULL, hInstance, NULL
	);
	ShowWindow(hWnd, SW_SHOW);

	//화면에 수신호 연결
	MSG msg = {};
	while(GetMessage(&msg, NULL, 0,0)){
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}

#endif