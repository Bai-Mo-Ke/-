#include "utils/log.h"

Log& Log::getInstance() {
    // TODO: 单例
    static Log instance;
    return instance;
}

Log::~Log() {
    // TODO: 关闭文件
}

void Log::setLogFile(const std::string& filepath) {
    // TODO: 打开/切换日志文件
    (void)filepath;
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
    // TODO: 格式化时间 + 级别 + 消息 → 输出到文件/控制台
    (void)level;
    (void)msg;
}

std::string Log::levelToString(LogLevel level) const {
    // TODO: 枚举 → 字符串
    (void)level;
    return "";
}
