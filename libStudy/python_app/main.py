import ctypes
import os

# 1. C++로 빌드된 CruxDll.dll 로드 (C++의 LoadLibraryA 역할)
dll_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "CruxDll.dll")
crux = ctypes.CDLL(dll_path)

# 2. C++ 함수의 매개변수 타입과 반환값 타입 지정 (int, int) -> int
crux.mul.argtypes = [ctypes.c_int, ctypes.c_int]
crux.mul.restype = ctypes.c_int

# 3. C++ DLL 함수 직접 실행
result = crux.mul(10, 20)
print(f"파이썬에서 호출한 C++ DLL 결과: {result}")
