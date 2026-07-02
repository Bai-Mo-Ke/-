#include "utils/log.h"
#include <iostream>
#include <iomanip>
#include <filesystem>
#include <ctime>

// ============================================================
// 单例
// ============================================================

Log& Log::getInstance() {
    static Log instance;
    return instance;
}

// ============================================================
// 构造 / 析构
// ============================================================

Log::Log() {
    std::error_code ec;
    std::filesystem::create_directory("log", ec);

    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << "log/rpg_"
        << std::setfill('0')
        << std::setw(4) << (tm.tm_year + 1900) << "-"
        << std::setw(2) << (tm.tm_mon + 1)     << "-"
        << std::setw(2) << tm.tm_mday           << "_"
        << std::setw(2) << tm.tm_hour           << "-"
        << std::setw(2) << tm.tm_min            << "-"
        << std::setw(2) << tm.tm_sec
        << ".log";

    setLogFile(oss.str());
}

Log::~Log() {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file.is_open()) {
        m_file << "\n";
        m_file.close();
    }
}

// ============================================================
// 配置
// ============================================================

void Log::setLogFile(const std::string& filepath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file.is_open()) {
        m_file.close();
    }
    m_file.open(filepath, std::ios::out | std::ios::app);
    m_fileOpened = m_file.is_open();
}

void Log::setLevel(int level) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_level = level;
}

int Log::getLevel() const {
    return m_level;
}

void Log::setConsoleOutput(bool enabled) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_consoleOut = enabled;
}

// ============================================================
// 日志方法
// ============================================================

void Log::log(int minLevel, const std::string& msg) {
    if (m_level < minLevel) return;

    std::lock_guard<std::mutex> lock(m_mutex);

    std::string line = "[" + nowString() + "] [" + levelTag(minLevel) + "] " + msg;

    if (m_consoleOut) {
        if (minLevel == 1) {
            std::cout << line << std::endl;
        } else {
            std::cout << line << std::endl;  // TODO: 可用灰色区分 level 2
        }
    }

    if (m_fileOpened && m_file.is_open()) {
        m_file << line << "\n";
        m_file.flush();
    }
}

// ============================================================
// 内部
// ============================================================

std::string Log::levelTag(int minLevel) const {
    switch (minLevel) {
        case 1:  return "重要";
        case 2:  return "调试";
        default: return "???";
    }
}

std::string Log::nowString() const {
    auto now = std::chrono::system_clock::now();
    auto t   = std::chrono::system_clock::to_time_t(now);
    auto ms  = std::chrono::duration_cast<std::chrono::milliseconds>(
                   now.time_since_epoch()) % 1000;

    auto tm = *std::localtime(&t);
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << tm.tm_hour   << ":"
        << std::setw(2) << tm.tm_min    << ":"
        << std::setw(2) << tm.tm_sec    << "."
        << std::setw(3) << ms.count();
    return oss.str();
}
