#include <gtest/gtest.h>
#include "shader.h"
#include "gl_loader.h"
#include "logger.h"
#include <GLFW/glfw3.h>
#include <filesystem>
#include <glm/gtc/type_ptr.hpp>

class ShaderTest : public ::testing::Test {
protected:
    GLFWwindow* window_ = nullptr;

    void SetUp() override {
        if (!glfwInit()) {
            GTEST_SKIP() << "Failed to initialize GLFW";
        }
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

        window_ = glfwCreateWindow(100, 100, "ShaderTest", nullptr, nullptr);
        if (!window_) {
            glfwTerminate();
            GTEST_SKIP() << "Failed to create GLFW window";
        }

        glfwMakeContextCurrent(window_);
        gl::initialize();
    }

    void TearDown() override {
        if (window_) {
            glfwDestroyWindow(window_);
            window_ = nullptr;
        }
        glfwTerminate();
    }

    std::string getShaderPath(const std::string& name) {
        std::filesystem::path base = std::filesystem::current_path();
        while (!base.empty() && base.filename() != "Cut3Flower") {
            base = base.parent_path();
        }
        if (base.empty()) {
            base = std::filesystem::current_path();
        }
        return (base / "shaders" / name).string();
    }
};

TEST_F(ShaderTest, LoadValidShaderFiles) {
    std::string vertPath = getShaderPath("flower.vert");
    std::string fragPath = getShaderPath("flower.frag");
    
    EXPECT_TRUE(std::filesystem::exists(vertPath)) << "Vertex shader not found: " << vertPath;
    EXPECT_TRUE(std::filesystem::exists(fragPath)) << "Fragment shader not found: " << fragPath;
    
    Shader shader(vertPath, fragPath);
    EXPECT_GT(shader.getProgram(), 0u);
}

TEST_F(ShaderTest, MoveConstructorTransfersOwnership) {
    std::string vertPath = getShaderPath("flower.vert");
    std::string fragPath = getShaderPath("flower.frag");
    
    Shader shader1(vertPath, fragPath);
    GLuint programId = shader1.getProgram();
    EXPECT_GT(programId, 0u);
    
    Shader shader2(std::move(shader1));
    EXPECT_EQ(shader2.getProgram(), programId);
    EXPECT_EQ(shader1.getProgram(), 0u);  // NOLINT(bugprone-use-after-move,clang-analyzer-cplusplus.Move)
}

TEST_F(ShaderTest, MoveAssignmentTransfersOwnership) {
    std::string vertPath = getShaderPath("flower.vert");
    std::string fragPath = getShaderPath("flower.frag");
    
    Shader shader1(vertPath, fragPath);
    GLuint programId = shader1.getProgram();
    EXPECT_GT(programId, 0u);
    
    Shader shader2;
    shader2 = std::move(shader1);
    EXPECT_EQ(shader2.getProgram(), programId);
    EXPECT_EQ(shader1.getProgram(), 0u);  // NOLINT(bugprone-use-after-move,clang-analyzer-cplusplus.Move)
}

TEST_F(ShaderTest, UseBindsProgram) {
    std::string vertPath = getShaderPath("flower.vert");
    std::string fragPath = getShaderPath("flower.frag");
    
    Shader shader(vertPath, fragPath);
    shader.use();
    GLint currentProgram = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &currentProgram);
    EXPECT_EQ(static_cast<GLuint>(currentProgram), shader.getProgram());
}

TEST_F(ShaderTest, SetUniforms) {
    std::string vertPath = getShaderPath("flower.vert");
    std::string fragPath = getShaderPath("flower.frag");
    
    Shader shader(vertPath, fragPath);
    shader.use();
    
    shader.setUniform("testBool", true);
    shader.setUniform("testInt", 42);
    shader.setUniform("testFloat", 3.14f);
    shader.setUniform("testVec3", 1.0f, 2.0f, 3.0f);
    shader.setUniform("testVec3Glm", glm::vec3(1.0f, 2.0f, 3.0f));
    
    glm::mat4 mat = glm::mat4(1.0f);
    shader.setUniform("testMat4", glm::value_ptr(mat), 1, false);
    
    float arr[4] = {1.0f, 2.0f, 3.0f, 4.0f};
    shader.setUniform("testArray", arr, 4);
    
    EXPECT_NO_THROW(shader.setUniform("nonExistent", true));
}

TEST_F(ShaderTest, InvalidFilePathHandlesGracefully) {
    Shader shader("nonexistent.vert", "nonexistent.frag");
    EXPECT_NO_THROW(shader.getProgram());
}

TEST_F(ShaderTest, DefaultConstructorCreatesEmptyShader) {
    Shader shader;
    EXPECT_EQ(shader.getProgram(), 0u);
}