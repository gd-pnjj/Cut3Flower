/**
 * @file logger.cpp
 * @brief Implementation of the singleton logger and its sinks.
 */
#include "logger.h"
#include <spdlog/pattern_formatter.h>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>

namespace flower3d {

Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

std::filesystem::path Logger::getDefaultLogDir() {
    std::filesystem::path baseDir = std::filesystem::current_path() / "logs";
    return baseDir;
}

std::shared_ptr<spdlog::logger> Logger::createLogger(LogLevel consoleLevel,
                                                      LogLevel fileLevel,
                                                      const std::filesystem::path& logDir,
                                                      size_t maxFileSize,
                                                      size_t maxFiles) {
    consoleSink_ = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    consoleSink_->set_level(consoleLevel);
    consoleSink_->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [%s:%#] %v");

    std::error_code ec;
    std::filesystem::create_directories(logDir, ec);

    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&time_t);
    std::ostringstream oss;
    oss << std::put_time(&tm, "flower3d_%Y%m%d_%H%M%S.log");
    auto logFilePath = logDir / oss.str();

    fileSink_ = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
        logFilePath.string(), maxFileSize, maxFiles);
    fileSink_->set_level(fileLevel);
    fileSink_->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%s:%#] %v");

    auto logger = std::make_shared<spdlog::logger>("flower3d",
        spdlog::sinks_init_list{consoleSink_, fileSink_});
    logger->set_level(spdlog::level::trace);
    logger->flush_on(spdlog::level::warn);

    return logger;
}

bool Logger::initialize(LogLevel consoleLevel, LogLevel fileLevel,
                        const std::filesystem::path& logDir,
                        size_t maxFileSize, size_t maxFiles) {
    if (initialized_) {
        return true;
    }

    try {
        logger_ = createLogger(consoleLevel, fileLevel, logDir, maxFileSize, maxFiles);
        spdlog::register_logger(logger_);
        initialized_ = true;

        logger_->info("Logger initialized - console: {}, file: {}, dir: {}",
                      spdlog::level::to_string_view(consoleLevel),
                      spdlog::level::to_string_view(fileLevel),
                      logDir.string());
        return true;
    } catch (const spdlog::spdlog_ex& ex) {
        std::cerr << "Logger init failed: " << ex.what() << '\n';
        return false;
    }
}

void Logger::shutdown() {
    // Use a static flag to ensure we only shutdown once
    static bool shuttingDown = false;
    if (shuttingDown || !initialized_ || !logger_) {
        return;
    }
    shuttingDown = true;

    try {
        logger_->info("Logger shutting down");
        logger_->flush();
    } catch (const std::exception& ex) {
        std::cerr << "Logger shutdown error: " << ex.what() << '\n';
    }

    try {
        spdlog::drop("flower3d");
    } catch (const std::exception& ex) {
        std::cerr << "Logger drop error: " << ex.what() << '\n';
    }

    logger_.reset();
    consoleSink_.reset();
    fileSink_.reset();
    initialized_ = false;
}

Logger::~Logger() {
    // Don't call shutdown() here - let OS clean up resources
    // shutdown() should be called explicitly before main() exits if needed
}

void Logger::setConsoleLevel(LogLevel level) {
    if (consoleSink_) { consoleSink_->set_level(level);
}
}

void Logger::setFileLevel(LogLevel level) {
    if (fileSink_) { fileSink_->set_level(level);
}
}

void Logger::setGlobalLevel(LogLevel level) {
    if (logger_) { logger_->set_level(level);
}
}

LogLevel Logger::getConsoleLevel() const {
    return consoleSink_ ? consoleSink_->level() : LogOff;
}

LogLevel Logger::getFileLevel() const {
    return fileSink_ ? fileSink_->level() : LogOff;
}

std::shared_ptr<spdlog::logger> Logger::getSpdLogger() const {
    return logger_;
}

std::filesystem::path Logger::getLogFilePath() const {
    if (fileSink_) {
        return fileSink_->filename();
    }
    return {};
}

void Logger::flush() {
    if (logger_) { logger_->flush();
}
}

} // namespace flower3d