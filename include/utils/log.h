#ifndef LOG_H
#define LOG_H

#include <string>
#include <fstream>
#include <mutex>
#include <chrono>
#include <sstream>

/**
 * 日志类 —— 单例，数字分级
 *
 *   0 = 静音，不输出任何日志
 *   1 = 重要事件（场景切换、资源加载成败、启动/退出）
 *   2 = 全部日志（含调试细节）
 *
 * 用法：
 *   Log::getInstance().setLevel(2);
 *   Log::log(1, "Scene changed");
 *   Log::log(2, "Frame 100 rendered");
 */
class Log {
public:
    static Log& getInstance();

    // === 配置 ===
    void setLogFile(const std::string& filepath);
    void setLevel(int level);          // 0/1/2
    int  getLevel() const;
    void setConsoleOutput(bool enabled);

    // === 日志方法 ===
    /// @param minLevel  该消息的"重要程度阈值"：1=重要，2=调试
    ///                 仅当全局 level >= minLevel 时才输出
    void log(int minLevel, const std::string& msg);


    // 禁止拷贝 / 移动
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;

private:
    Log();
    ~Log();

    void write(const std::string& line);
    std::string levelTag(int minLevel) const;
    std::string nowString() const;

    std::ofstream m_file;
    std::mutex    m_mutex;
    int           m_level       = 2;   // 默认全量
    bool          m_consoleOut  = true;
    bool          m_fileOpened  = false;
};

#endif // LOG_H
