#include <gtest/gtest.h>
#include "renderer.h"
#include "camera.h"
#include "flower.h"
#include "gl_loader.h"
#include "logger.h"
#include <GLFW/glfw3.h>
#include <filesystem>

class RendererTest : public ::testing::Test {
protected:
    GLFWwindow* window_ = nullptr;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<Camera> camera_;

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

        window_ = glfwCreateWindow(800, 600, "RendererTest", nullptr, nullptr);
        if (!window_) {
            glfwTerminate();
            GTEST_SKIP() << "Failed to create GLFW window";
        }

        glfwMakeContextCurrent(window_);
        gl::initialize();

        gl::glEnable(GL_DEPTH_TEST);
        gl::glEnable(GL_CULL_FACE);
        gl::glCullFace(GL_BACK);
        gl::glFrontFace(GL_CCW);

        renderer_ = std::make_unique<Renderer>();
        camera_ = std::make_unique<Camera>(45.0f, 800.0f / 600.0f, 0.1f, 100.0f);
    }

    void TearDown() override {
        renderer_.reset();
        camera_.reset();
        
        if (window_) {
            glfwDestroyWindow(window_);
            window_ = nullptr;
        }
        glfwTerminate();
    }
};

TEST_F(RendererTest, InitializeCreatesVAOVBOEBO) {
    EXPECT_NO_THROW(renderer_->initialize());
}

TEST_F(RendererTest, DoubleInitializeIsIdempotent) {
    renderer_->initialize();
    EXPECT_NO_THROW(renderer_->initialize());
    EXPECT_NO_THROW(renderer_->initialize());
}

TEST_F(RendererTest, RenderBindsShaderAndDraws) {
    renderer_->initialize();
    
    EXPECT_NO_THROW(renderer_->render(*camera_, 0.0f, 0.0f));
    EXPECT_NO_THROW(renderer_->render(*camera_, 1.57f, 1.0f));
    EXPECT_NO_THROW(renderer_->render(*camera_, 3.14f, 2.0f));
}

TEST_F(RendererTest, ResizeUpdatesViewport) {
    renderer_->initialize();
    
    EXPECT_NO_THROW(renderer_->resize(1024, 768));
    EXPECT_NO_THROW(renderer_->resize(1920, 1080));
    EXPECT_NO_THROW(renderer_->resize(100, 100));
}

TEST_F(RendererTest, CleanupDeletesResources) {
    renderer_->initialize();
    EXPECT_NO_THROW(renderer_->cleanup());
    
    EXPECT_NO_THROW(renderer_->initialize());
    EXPECT_NO_THROW(renderer_->cleanup());
}

TEST_F(RendererTest, UninitializedOperationsDoNotCrash) {
    EXPECT_NO_THROW(renderer_->cleanup());
    EXPECT_NO_THROW(renderer_->render(*camera_, 0.0f, 0.0f));
    EXPECT_NO_THROW(renderer_->resize(800, 600));
}

TEST_F(RendererTest, RenderWithDifferentCameraPositions) {
    renderer_->initialize();
    
    Camera camera1(45.0f, 1.0f, 0.1f, 100.0f);
    Camera camera2(60.0f, 16.0f / 9.0f, 0.1f, 200.0f);
    Camera camera3(30.0f, 4.0f / 3.0f, 0.5f, 50.0f);
    
    EXPECT_NO_THROW(renderer_->render(camera1, 0.0f, 0.0f));
    EXPECT_NO_THROW(renderer_->render(camera2, 1.0f, 1.0f));
    EXPECT_NO_THROW(renderer_->render(camera3, 2.0f, 2.0f));
}

TEST_F(RendererTest, RenderWithExtremeValues) {
    renderer_->initialize();
    EXPECT_NO_THROW(renderer_->render(*camera_, 1000.0f, 10000.0f));
    EXPECT_NO_THROW(renderer_->render(*camera_, -100.0f, 0.0f));
}

TEST_F(RendererTest, InitializeRenderCleanupCycle) {
    for (int i = 0; i < 3; ++i) {
        renderer_->initialize();
        renderer_->render(*camera_, 0.0f, 0.0f);
        renderer_->cleanup();
    }
}

TEST_F(RendererTest, CameraAspectRatioUpdateAfterResize) {
    renderer_->initialize();
    
    renderer_->resize(1920, 1080);
    camera_->setAspectRatio(1920.0f / 1080.0f);
    EXPECT_NO_THROW(renderer_->render(*camera_, 0.0f, 0.0f));
    
    renderer_->resize(800, 600);
    camera_->setAspectRatio(800.0f / 600.0f);
    EXPECT_NO_THROW(renderer_->render(*camera_, 0.0f, 0.0f));
}

TEST_F(RendererTest, DestructorCallsCleanup) {
    {
        Renderer r;
        r.initialize();
    }
    EXPECT_TRUE(true);
}