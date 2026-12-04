/**
 * @file main.cpp
 * @brief Program entry point: logger setup and application run.
 */
#include "application.h"
#include "logger.h"
#include "version.h"
#include <exception>
#include <iostream>

namespace {

int runApplication() {
    FLOG_INFO("Starting {} v{}", FLOWER3D_PROJECT_NAME, FLOWER3D_PROJECT_VERSION);

    Application app(800, 500, FLOWER3D_PROJECT_NAME " v" FLOWER3D_PROJECT_VERSION);

    std::cout << FLOWER3D_PROJECT_NAME << " v" << FLOWER3D_PROJECT_VERSION << '\n';

    if (!app.initialize()) {
        FLOG_ERROR("Failed to initialize application");
        return -1;
    }

    app.run();
    // app.shutdown() called automatically via destructor

    FLOG_INFO("Application exited cleanly");
    return 0;
}

}  // namespace

int main() {
    try {
        // Initialize logger first
        auto& logger = flower3d::Logger::instance();
        if (!logger.initialize(flower3d::LogInfo, flower3d::LogTrace)) {
            std::cerr << "Failed to initialize logger\n";
            return -1;
        }

        return runApplication();
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return -1;
    } catch (...) {
        std::cerr << "Fatal error: unknown exception\n";
        return -1;
    }
}