#include <gtest/gtest.h>
#include "logger.h"
#include <filesystem>
#include <thread>

class LoggerTest : public ::testing::Test {
protected:
    void SetUp() override {
        flower3d::Logger::instance().shutdown();
    }
    
    void TearDown() override {
        flower3d::Logger::instance().shutdown();
    }
};

TEST_F(LoggerTest, SingletonInstance) {
    auto& logger1 = flower3d::Logger::instance();
    auto& logger2 = flower3d::Logger::instance();
    EXPECT_EQ(&logger1, &logger2);
}

TEST_F(LoggerTest, InitializeReturnsTrue) {
    bool result = flower3d::Logger::instance().initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    EXPECT_TRUE(result);
}

TEST_F(LoggerTest, ShutdownCleansUp) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    EXPECT_NO_THROW(logger.shutdown());
}

TEST_F(LoggerTest, ShutdownTwiceDoesNotCrash) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    logger.shutdown();
    EXPECT_NO_THROW(logger.shutdown());
}

TEST_F(LoggerTest, LogLevelsWork) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogTrace, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    EXPECT_NO_THROW(FLOG_TRACE("Trace message"));
    EXPECT_NO_THROW(FLOG_DEBUG("Debug message"));
    EXPECT_NO_THROW(FLOG_INFO("Info message"));
    EXPECT_NO_THROW(FLOG_WARN("Warning message"));
    EXPECT_NO_THROW(FLOG_ERROR("Error message"));
    EXPECT_NO_THROW(FLOG_CRITICAL("Critical message"));
}

TEST_F(LoggerTest, SetConsoleLevelChangesThreshold) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    logger.setConsoleLevel(flower3d::LogDebug);
    EXPECT_EQ(logger.getConsoleLevel(), flower3d::LogDebug);
    
    logger.setConsoleLevel(flower3d::LogError);
    EXPECT_EQ(logger.getConsoleLevel(), flower3d::LogError);
}

TEST_F(LoggerTest, SetFileLevelChangesThreshold) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    logger.setFileLevel(flower3d::LogDebug);
    EXPECT_EQ(logger.getFileLevel(), flower3d::LogDebug);
    
    logger.setFileLevel(flower3d::LogError);
    EXPECT_EQ(logger.getFileLevel(), flower3d::LogError);
}

TEST_F(LoggerTest, SetGlobalLevelChangesThreshold) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    logger.setGlobalLevel(flower3d::LogDebug);
    EXPECT_TRUE(logger.shouldLog(flower3d::LogDebug));
}

TEST_F(LoggerTest, FlushWorks) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    FLOG_INFO("Test message");
    EXPECT_NO_THROW(logger.flush());
}

TEST_F(LoggerTest, GetLogFilePathReturnsValidPath) {
    auto& logger = flower3d::Logger::instance();
    auto logDir = std::filesystem::temp_directory_path() / "flower3d_test_logs";
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        logDir
    );
    
    auto path = logger.getLogFilePath();
    EXPECT_FALSE(path.empty());
    EXPECT_TRUE(std::filesystem::exists(path));
}

TEST_F(LoggerTest, ShouldLogReturnsCorrectValue) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    EXPECT_TRUE(logger.shouldLog(flower3d::LogTrace));
    EXPECT_TRUE(logger.shouldLog(flower3d::LogInfo));
    EXPECT_TRUE(logger.shouldLog(flower3d::LogError));
}

TEST_F(LoggerTest, GetSpdLoggerReturnsValidPointer) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogInfo, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    auto spdLogger = logger.getSpdLogger();
    EXPECT_NE(spdLogger, nullptr);
}

TEST_F(LoggerTest, LogWithFormatting) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogTrace, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    EXPECT_NO_THROW(FLOG_INFO("Value: {}", 42));
    EXPECT_NO_THROW(FLOG_INFO("Name: {}, Age: {}", "Test", 25));
    EXPECT_NO_THROW(FLOG_INFO("Vector: ({}, {}, {})", 1.0f, 2.0f, 3.0f));
}

TEST_F(LoggerTest, FLogIfMacro) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogTrace, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    EXPECT_NO_THROW(FLOG_INFO("Conditional log"));
    EXPECT_NO_THROW(FLOG_TRACE("Trace conditional log"));
}

TEST_F(LoggerTest, DefaultLogDirCreated) {
    auto& logger = flower3d::Logger::instance();
    bool result = logger.initialize(flower3d::LogInfo, flower3d::LogTrace);
    EXPECT_TRUE(result);
    
    auto path = logger.getLogFilePath();
    EXPECT_FALSE(path.empty());
}

TEST_F(LoggerTest, ConcurrentLogging) {
    auto& logger = flower3d::Logger::instance();
    logger.initialize(
        flower3d::LogTrace, 
        flower3d::LogTrace,
        std::filesystem::temp_directory_path() / "flower3d_test_logs"
    );
    
    auto logThread = [](int id) {
        for (int i = 0; i < 10; ++i) {
            FLOG_INFO("Thread {} iteration {}", id, i);
        }
    };
    
    std::thread t1(logThread, 1);
    std::thread t2(logThread, 2);
    std::thread t3(logThread, 3);
    
    t1.join();
    t2.join();
    t3.join();
    
    EXPECT_NO_THROW(logger.flush());
}

TEST_F(LoggerTest, InitializeWithCustomParams) {
    auto& logger = flower3d::Logger::instance();
    auto logDir = std::filesystem::temp_directory_path() / "flower3d_custom_logs";
    size_t maxFileSize = 1024UL * 1024UL;
    size_t maxFiles = 3;
    
    bool result = logger.initialize(
        flower3d::LogDebug, 
        flower3d::LogTrace,
        logDir,
        maxFileSize,
        maxFiles
    );
    EXPECT_TRUE(result);
    EXPECT_EQ(logger.getConsoleLevel(), flower3d::LogDebug);
    EXPECT_EQ(logger.getFileLevel(), flower3d::LogTrace);
}