#include <vector>
#include <string>
#include <time.h>
#include <chrono>
#include <ctime>
#include <mutex>
#include <iostream>


std::string GetTimestamp() 
{
    auto t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return std::string(buf);
}

enum class LogType
{
    LOG_NORMAL = 0,
    LOG_COMMENT,
    LOG_ERROR
};

class Log
{
private:
    Log()
    {
        logs_vector.reserve(max_size);
        std::cout << "(Log) make instance" << std::endl;
    };
    ~Log() = default;
    std::vector<std::string> logs_vector;
    mutable std::mutex mtx;
    // Волшебная константа max_size
    // В задании написанно 10
    // Возможность менять кол-во выводимых сообщений
    // требует уточнения требований
    const size_t max_size = 10;

public:
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;
    Log(Log&&) = delete;
    Log& operator=(Log&&) = delete;

    static Log& GetInstance()
    {
        static Log instance;
        return instance;
    }
    
    void WriteMessage(LogType type, const std::string& msg)
    {
        std::lock_guard<std::mutex>lock(mtx);

        if ( logs_vector.size() >= max_size )
        {
            logs_vector.erase(logs_vector.begin());
        }
        std::string time_str = GetTimestamp();
        std::string type_str;
        switch (type)
        {
        case LogType::LOG_NORMAL:
            type_str = "NORMAL";
            break;
        case LogType::LOG_COMMENT:
            type_str = "COMMENT";
            break;
        case LogType::LOG_ERROR:
            type_str = "ERROR";
            break;
        default:
            type_str = "UNKNOWN";
            break;
        }
        std::string log = time_str + " (" + type_str + ") : " + msg;
        logs_vector.push_back(log);
    }

    void Print()
    {
        std::lock_guard<std::mutex>lock(mtx);
        std::cout << "--------------LOG LIST--------------" << std::endl;
        for (const auto& log_str: logs_vector)
            std::cout << log_str << std::endl;
        std::cout << std::endl;
    }
};