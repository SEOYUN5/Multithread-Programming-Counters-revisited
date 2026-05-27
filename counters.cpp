//명령 인수 항목에 입력해 실행해야 합니다.

#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <chrono>
#include <atomic>
#include <memory>
#include <mutex>
#include <conio.h>
#include <windows.h>

using namespace std; 

int n = 0, freq = 0, max_count = 0;
vector<shared_ptr<atomic<int>>> counters;
vector<shared_ptr<atomic<bool>>> counter_active;
atomic<bool> running(false);
int current_counter = 0;
mutex print_mutex;

void gotoxy(int x, int y) { // x,y 함수 생성
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) }; // 윈도우 좌표 크기를 가지고 있는 pos를  x,y 형변환 한것
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos); // cmd창의 제어권을 윈도우에게 받아 와서 pos값으로 이동하는 코드
}

bool parse_arguments(int argc, char* argv[]) {
    if (argc != 4) { // 만약 4가 아니면 입력 잘못했어요 하고 종료 시킴
        cout << "Usage: counter.exe n=<1~16> freq=<Hz> max=<value>" << endl;
        return false;
    }
    for (int i = 1; i < 4; ++i) { //1 ~ 3까지
        string arg(argv[i]); // arg(argv[i]) 값을 string으로 바꿈
        size_t pos = arg.find("="); //입력된 값중 =을 찾아 인덱스 값을 pos에 넣음
        if (pos == string::npos || pos == arg.length() - 1) return false; // 만약 pos가 0 이거나 pos 값이 arg크기에 -1 한 값이 같으면 false 출력
        string key = arg.substr(0, pos); // arg에서 인덱스 값이 0 부터 pos까지 짤라서 (= 앞까지) key값에 저장
        int value = atoi(arg.substr(pos + 1).c_str()); // value라는 값은 인덱스 값이 pos + 1 값을 추출하여 문자열을 정수형으로 변환후 값을 넣음
        if (key == "n") n = value; // ㅏkey값이 n이면 n 값은 value가 됨
        else if (key == "freq") freq = value; // key값이 freq이면 freq값을 value에 넣음
        else if (key == "max") max_count = value; // 위랑 같은 맥락
        else return false;// 다 아니면 false 출력
    }
    return n >= 1 && n <= 16 && freq > 0 && max_count > 0; //n 값이 1~ 16 이고 freq값이 0 이상 max_countrk 0 이상이면 리턴한다
}

void counter_thread(int id) {
    int value = 0; // 변수 선언 및 초기화
    while (running) { // 스위치가 on이면 계속 off면 종료
        if (counter_active[id]->load()) { // counter_active의 id의 값을 load로 안전하게 들고온후 true false를 정하고
            this_thread::sleep_for(chrono::milliseconds(1000 / freq)); // 스레드를 1000 / freq한 시간으로 값을 저장
            value = (value + 1) % max_count; // value값에 1씩 더해서 최대값까지 올리다 값이 넘으면 0으로 바꿈
            counters[id]->store(value); //value를 원자적으로 저장
        } else {
            this_thread::sleep_for(chrono::milliseconds(100)); // false 면 일시정지 0.1초씩 한다 
        }
    }
}

void print_status() {
    for (int i = 0; i < n; ++i) {
        gotoxy(0, i);// 좌표를 (0, i )로 이동
        cout << "counter" << i << " : " << counters[i]->load() << " ("
             << (counter_active[i]->load() ? "counting" : "paused") << ")      ";
    } // 숫자를 출력하고 스위치를 판별하여가 켜저있으면 counting 꺼저있으면 paused
    gotoxy(0, n);// 좌표 이동
    cout << "current: counter" << current_counter << " ("
         << (counter_active[current_counter]->load() ? "counting" : "paused") << ")      ";
}  
void system_message(const string& msg, int line) {
    gotoxy(0, n + line);
    cout << msg << "                                       ";
}

void ui_thread() {
    while (running) {
        print_mutex.lock();
        print_status();
        print_mutex.unlock();

        if (_kbhit()) {
            int key = _getch();
            if (key == 'q') {
                running = false;
                break;
            } else if (key == ' ') {
                bool state = !counter_active[current_counter]->load();
                counter_active[current_counter]->store(state);
                system_message("counter" + to_string(current_counter) +
                               (state ? " activated" : " paused"), 1);
            } else if (key == 'n') {
                int prev = current_counter;
                current_counter = (current_counter + 1) % n;
                system_message("counter" + to_string(prev) + " -> counter" +
                               to_string(current_counter), 0);
            }
        }
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

int main(int argc, char* argv[]) {
    if (!parse_arguments(argc, argv)) return 1;

    counters.resize(n);
    counter_active.resize(n);
    for (int i = 0; i < n; ++i) {
        counters[i] = make_shared<atomic<int>>(0);
        counter_active[i] = make_shared<atomic<bool>>(false);
    }

    running = true;

    vector<thread> threads;
    for (int i = 0; i < n; ++i)
        threads.emplace_back(counter_thread, i);

    thread ui(ui_thread);
    ui.join();

    running = false;
    for (auto& t : threads) t.join();

    return 0;
}
