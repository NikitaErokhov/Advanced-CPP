#include "log.h"
#include <thread>

// Проверял при max_size = 3;
void Thread1() {
    Log& log = Log::GetInstance();
    log.WriteMessage(LogType::LOG_NORMAL, "Thread 1: doing smth important");
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    log.WriteMessage(LogType::LOG_NORMAL, "Thread 1: i want to sleep...");
}

void Thread2() {
    Log& log = Log::GetInstance();
    log.WriteMessage(LogType::LOG_COMMENT, "Thread 2: using raw pointers");
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    log.WriteMessage(LogType::LOG_ERROR, "Thread 2: error happens! help me!");
}

int main() {
    std::thread t1(Thread1);
    std::thread t2(Thread2);
    t1.join();
    t2.join();
    
    Log::GetInstance().Print();
    
    return 0;
}