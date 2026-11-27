#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

// 1. 조합키 비트 플래그
enum class ModifierKey : unsigned char {
    None = 0,
    Shift = 1 << 0, // 0001 (1)
    Ctrl = 1 << 1, // 0010 (2)
    Alt = 1 << 2  // 0100 (4)
};

// 단축키 정보 구조체
struct KeyChord {
    int vKey;
    unsigned char modifiers;
};

class InputBindingManager {
private:
    // TODO: 적절한 컨테이너들을 멤버 변수로 선언하세요.
    // 힌트: 액션 이름으로 검색하는 맵, 또는 빠른 조회를 위한 구조 설계

public:
    // 단축키 등록
    void RegisterAction(const std::string& actionName, int vKey, unsigned char modifiers) {
        // TODO: 구현
    }

    // 입력 발생 시 매칭되는 액션 반환
    std::string CheckTriggeredAction(int pressedKey, unsigned char currentModifiers) {
        // TODO: 구현
        return "";
    }

    // 특정 키에 물려있는 모든 액션 목록 반환
    std::vector<std::string> GetActionsByKey(int vKey) {
        std::vector<std::string> result;
        // TODO: 구현
        return result;
    }
};

// [검증용 main]
int main() {
    InputBindingManager manager;

    unsigned char ctrl = (unsigned char)ModifierKey::Ctrl;
    unsigned char shift = (unsigned char)ModifierKey::Shift;
    unsigned char none = (unsigned char)ModifierKey::None;

    // 단축키 등록
    manager.RegisterAction("Save", 'S', ctrl);              // Ctrl + S
    manager.RegisterAction("SaveAs", 'S', ctrl | shift);     // Ctrl + Shift + S
    manager.RegisterAction("Jump", 0x20, none);             // Space (0x20)

    // 테스트 1: Ctrl + S 입력 시 "Save" 트리거 확인
    std::cout << "Trigger: " << manager.CheckTriggeredAction('S', ctrl) << "\n"; // 출력: Save

    // 테스트 2: Ctrl + Shift + S 입력 시 "SaveAs" 트리거 확인
    std::cout << "Trigger: " << manager.CheckTriggeredAction('S', ctrl | shift) << "\n"; // 출력: SaveAs

    // 테스트 3: 'S' 키에 물린 모든 액션 조회 ("Save", "SaveAs")
    auto sActions = manager.GetActionsByKey('S');
    std::cout << "'S' Key Actions count: " << sActions.size() << "\n"; // 출력: 2

    return 0;
}

#if 0
#include <iostream>
#include <Windows.h>

// TODO: 구현부 작성
DWORD PackCoordinates(short x, short y) {
    // 코드를 작성하세요
    return ((DWORD)(unsigned short)x) | (((DWORD)(unsigned short)y) << 16);
}

void UnpackCoordinates(DWORD packed, short* outX, short* outY) {
    // 포인터 유효성 검사 (nullptr 방어)
    if (outX) *outX = (short)(packed & 0xFFFF);        // 하위 16비트 추출
    if (outY) *outY = (short)((packed >> 16) & 0xFFFF); // 상위 16비트 추출
}

//2번문제
struct BoardConfig {
    int startX = 100;
    int startY = 80;
    int tileSize = 40;
    int rows = 10;
    int cols = 10;
};

// TODO: 구현부 작성
bool HitTestGrid(const BoardConfig& config, int mouseX, int mouseY, int* outRow, int* outCol) {
    // 코드를 작성하세요
    if (mouseX > config.startX && mouseX < config.startX + (config.tileSize * config.rows) &&
        mouseY > config.startY && mouseY < config.startY + (config.tileSize * config.cols)) {
        *outRow = (mouseX - config.startX) / config.tileSize;
        *outCol = (mouseY - config.startY) / config.tileSize;
        return true;
    }
    return false;
}

#endif