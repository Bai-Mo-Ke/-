#include "utils/log.h"
#include <iostream>
#include <chrono>
#include <iomanip>

Log& Log::getInstance() {
    static Log instance;
    return instance;
}

Log::~Log() {
    if (m_file.is_open()) {
        m_file.close();
    }
}

void Log::setLogFile(const std::string& filepath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_file.is_open()) {
        m_file.close();
    }
    m_file.open(filepath, std::ios::out | std::ios::app);
}

void Log::setLogLevel(LogLevel level) {
    m_minLevel = level;
}

void Log::debug(const std::string& msg) {
    write(LogLevel::DEBUG, msg);
}

void Log::info(const std::string& msg) {
    write(LogLevel::INFO, msg);
}

void Log::warning(const std::string& msg) {
    write(LogLevel::WARNING, msg);
}

void Log::error(const std::string& msg) {
    write(LogLevel::ERROR, msg);
}

void Log::write(LogLevel level, const std::string& msg) {
    if (level < m_minLevel) return;

    std::lock_guard<std::mutex> lock(m_mutex);

    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::ostream& out = m_file.is_open() ? m_file : std::cout;
    out << "[" << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
        << "] [" << levelToString(level) << "] " << msg << std::endl;
}

std::string Log::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARN";
        case LogLevel::ERROR:   return "ERROR";
    }
    return "UNKNOWN";
}
