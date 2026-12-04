/**
 * @file logger.h
 * @brief Singleton logger with console and rotating file sinks (spdlog).
 */
#pragma once

#include <string>
#include <string_view>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <filesystem>

namespace flower3d {

using LogLevel = spdlog::level::level_enum;
static constexpr LogLevel LogTrace    = spdlog::level::trace;
static constexpr LogLevel LogDebug    = spdlog::level::debug;
static constexpr LogLevel LogInfo     = spdlog::level::info;
static constexpr LogLevel LogWarning  = spdlog::level::warn;
static constexpr LogLevel LogError    = spdlog::level::err;
static constexpr LogLevel LogCritical = spdlog::level::critical;
static constexpr LogLevel LogOff      = spdlog::level::off;

class Logger {
public:
    static Logger& instance();

    bool initialize(LogLevel consoleLevel = LogInfo,
                    LogLevel fileLevel = LogTrace,
                    const std::filesystem::path& logDir = getDefaultLogDir(),
                    size_t maxFileSize = 10UL * 1024UL * 1024UL,
                    size_t maxFiles = 5);

    void shutdown();

    void setConsoleLevel(LogLevel level);
    void setFileLevel(LogLevel level);
    void setGlobalLevel(LogLevel level);
    [[nodiscard]] LogLevel getConsoleLevel() const;
    [[nodiscard]] LogLevel getFileLevel() const;

    [[nodiscard]] std::shared_ptr<spdlog::logger> getSpdLogger() const;

    // Use spdlog's fmt directly (works with C++17)
    template<typename... Args>
    void trace(const char* fmt, Args&&... args) {
        if (logger_) { logger_->trace(fmt, std::forward<Args>(args)...);
}
    }

    template<typename... Args>
    void debug(const char* fmt, Args&&... args) {
        if (logger_) { logger_->debug(fmt, std::forward<Args>(args)...);
}
    }

    template<typename... Args>
    void info(const char* fmt, Args&&... args) {
        if (logger_) { logger_->info(fmt, std::forward<Args>(args)...);
}
    }

    template<typename... Args>
    void warn(const char* fmt, Args&&... args) {
        if (logger_) { logger_->warn(fmt, std::forward<Args>(args)...);
}
    }

    template<typename... Args>
    void error(const char* fmt, Args&&... args) {
        if (logger_) { logger_->error(fmt, std::forward<Args>(args)...);
}
    }

    template<typename... Args>
    void critical(const char* fmt, Args&&... args) {
        if (logger_) { logger_->critical(fmt, std::forward<Args>(args)...);
}
    }

    [[nodiscard]] bool shouldLog(LogLevel level) const {
        return logger_ && logger_->should_log(level);
    }

    [[nodiscard]] std::filesystem::path getLogFilePath() const;

    void flush();

private:
    Logger() = default;
    ~Logger();

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static std::filesystem::path getDefaultLogDir();
    std::shared_ptr<spdlog::logger> createLogger(LogLevel consoleLevel,
                                                  LogLevel fileLevel,
                                                  const std::filesystem::path& logDir,
                                                  size_t maxFileSize,
                                                  size_t maxFiles);

    std::shared_ptr<spdlog::logger> logger_;
    std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> consoleSink_;
    std::shared_ptr<spdlog::sinks::rotating_file_sink_mt> fileSink_;
    bool initialized_ = false;
};

#define FLOG_TRACE(...)   flower3d::Logger::instance().trace(__VA_ARGS__)
#define FLOG_DEBUG(...)   flower3d::Logger::instance().debug(__VA_ARGS__)
#define FLOG_INFO(...)    flower3d::Logger::instance().info(__VA_ARGS__)
#define FLOG_WARN(...)    flower3d::Logger::instance().warn(__VA_ARGS__)
#define FLOG_ERROR(...)   flower3d::Logger::instance().error(__VA_ARGS__)
#define FLOG_CRITICAL(...) flower3d::Logger::instance().critical(__VA_ARGS__)

#define FLOG_IF(level, ...) \
    do { if (flower3d::Logger::instance().shouldLog(level)) flower3d::Logger::instance().log(level, __VA_ARGS__); } while(0)

} // namespace flower3d