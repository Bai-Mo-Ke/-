#ifndef LOG_H
#define LOG_H

#include <string>
#include <fstream>
#include <mutex>

/**
 * 日志类 —— 单例模式
 * 支持分级日志输出到文件
 */
enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class Log {
public:
    static Log& getInstance();

    void setLogFile(const std::string& filepath);
    void setLogLevel(LogLevel level);

    void debug(const std::string& msg);
    void info(const std::string& msg);
    void warning(const std::string& msg);
    void error(const std::string& msg);

    // 禁止拷贝
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;

private:
    Log() = default;
    ~Log();

    void write(LogLevel level, const std::string& msg);
    std::string levelToString(LogLevel level) const;

    std::ofstream m_file;
    LogLevel m_minLevel = LogLevel::DEBUG;
    std::mutex m_mutex;
};

#endif // LOG_H
