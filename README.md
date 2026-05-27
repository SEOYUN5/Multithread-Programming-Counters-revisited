**동기화**

std::atomic<int> / std::atomic<bool> - 카운터 값과 상태 플래그를 스레드 안전하게 읽고 쓰기 (store() / load())
std::mutex - 콘솔 출력 구간을 한 스레드만 접근하도록 보호 (lock() / unlock())
atomic<bool> running 플래그 - 모든 스레드에 종료 신호 전달

**메모리 관리**

std::shared_ptr - 카운터 객체를 스레드 간 안전하게 공유
make_shared<atomic<int>> / make_shared<atomic<bool>> - 동적 할당

**콘솔 출력**

gotoxy() - 커서 위치 이동으로 화면 같은 자리에 덮어쓰기 출력 (깜빡임 방지)
_kbhit() / _getch() - 논블로킹 키 입력 처리


**개발 환경**

Language: C++17
OS: Windows
IDE: Visual Studio
