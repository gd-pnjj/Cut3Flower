add_executable(test_flower
    test_flower.cpp
    ${PROJECT_SOURCE_DIR}/src/flower.cpp
    ${PROJECT_SOURCE_DIR}/src/logger.cpp
)

target_include_directories(test_flower PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(test_flower PRIVATE
    glm::glm
    spdlog::spdlog
    GTest::gtest_main
)

target_compile_features(test_flower PRIVATE cxx_std_17)

gtest_discover_tests(test_flower)


# Camera tests (no GL deps)
add_executable(test_camera
    test_camera.cpp
    ${PROJECT_SOURCE_DIR}/src/camera.cpp
    ${PROJECT_SOURCE_DIR}/src/logger.cpp
)

target_include_directories(test_camera PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(test_camera PRIVATE
    glm::glm
    spdlog::spdlog
    GTest::gtest_main
)

target_compile_features(test_camera PRIVATE cxx_std_17)

gtest_discover_tests(test_camera)


# Logger tests (no GL deps)
add_executable(test_logger
    test_logger.cpp
    ${PROJECT_SOURCE_DIR}/src/logger.cpp
)

target_include_directories(test_logger PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(test_logger PRIVATE
    spdlog::spdlog
    GTest::gtest_main
)

target_compile_features(test_logger PRIVATE cxx_std_17)

gtest_discover_tests(test_logger)


# Shader tests (needs GL)
add_executable(test_shader
    test_shader.cpp
    ${PROJECT_SOURCE_DIR}/src/shader.cpp
    ${PROJECT_SOURCE_DIR}/src/logger.cpp
    ${PROJECT_SOURCE_DIR}/src/gl_loader.cpp
)

target_include_directories(test_shader PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(test_shader PRIVATE
    glm::glm
    spdlog::spdlog
    OpenGL::GL
    glfw
    GTest::gtest_main
)

target_compile_features(test_shader PRIVATE cxx_std_17)

gtest_discover_tests(test_shader)


# Renderer tests (needs GL + Shader + Camera + Flower)
add_executable(test_renderer
    test_renderer.cpp
    ${PROJECT_SOURCE_DIR}/src/renderer.cpp
    ${PROJECT_SOURCE_DIR}/src/shader.cpp
    ${PROJECT_SOURCE_DIR}/src/camera.cpp
    ${PROJECT_SOURCE_DIR}/src/flower.cpp
    ${PROJECT_SOURCE_DIR}/src/logger.cpp
    ${PROJECT_SOURCE_DIR}/src/gl_loader.cpp
)

target_include_directories(test_renderer PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(test_renderer PRIVATE
    glm::glm
    spdlog::spdlog
    OpenGL::GL
    glfw
    GTest::gtest_main
)

target_compile_features(test_renderer PRIVATE cxx_std_17)

gtest_discover_tests(test_renderer)