# 실행파일 생성
add_executable(App "main.cpp")

# 정적 lib 파일 연결
target_link_libraries(App PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lib/libproject.lib")