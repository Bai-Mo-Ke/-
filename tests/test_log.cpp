#include <gtest/gtest.h>
#include "utils/log.h"
#include <fstream>
#include <string>

// 日志类单元测试
// 测试项：
// 1. 单例模式正确性
// 2. 日志级别过滤
// 3. 日志写入文件
// 4. 线程安全

TEST(LogTest, SingletonReturnsSameInstance) {
    Log& a = Log::getInstance();
    Log& b = Log::getInstance();
    EXPECT_EQ(&a, &b);
}

TEST(LogTest, WriteInfoDoesNotCrash) {
    Log& log = Log::getInstance();
    EXPECT_NO_THROW(log.info("test message"));
}

// TODO: 补充更多测试用例
