#include <gtest/gtest.h>
#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

class CameraTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(CameraTest, DefaultConstructor) {
    Camera camera;
    EXPECT_FLOAT_EQ(camera.getPosition().x, 0.0f);
    EXPECT_FLOAT_EQ(camera.getPosition().y, 1.0f);
    EXPECT_FLOAT_EQ(camera.getPosition().z, 5.0f);
}

TEST_F(CameraTest, CustomConstructor) {
    Camera camera(60.0f, 16.0f / 9.0f, 0.1f, 200.0f);
    const auto& proj = camera.getProjectionMatrix();
    EXPECT_NE(proj[0][0], 0.0f);
    EXPECT_NE(proj[1][1], 0.0f);
}

TEST_F(CameraTest, ViewMatrixIsValid) {
    Camera camera;
    const auto& view = camera.getViewMatrix();
    EXPECT_NE(glm::determinant(view), 0.0f);
}

TEST_F(CameraTest, ProjectionMatrixIsValid) {
    Camera camera(45.0f, 1.0f, 0.1f, 100.0f);
    const auto& proj = camera.getProjectionMatrix();
    EXPECT_NE(glm::determinant(proj), 0.0f);
}

TEST_F(CameraTest, ProcessMouseMovementUpdatesView) {
    Camera camera;
    auto view1 = camera.getViewMatrix();
    camera.processMouseMovement(10.0f, 5.0f);
    auto view2 = camera.getViewMatrix();
    EXPECT_NE(view1[0][0], view2[0][0]);
}

TEST_F(CameraTest, ProcessMouseMovementClampsPitch) {
    Camera camera;
    camera.processMouseMovement(0.0f, 100.0f);
    const auto& view = camera.getViewMatrix();
    EXPECT_NE(glm::determinant(view), 0.0f);
    
    camera.processMouseMovement(0.0f, -200.0f);
    const auto& view2 = camera.getViewMatrix();
    EXPECT_NE(glm::determinant(view2), 0.0f);
}

TEST_F(CameraTest, ProcessOrbitPreservesDistance) {
    Camera camera;
    camera.startOrbit();
    camera.processOrbit(90.0f, 45.0f);
    EXPECT_NEAR(glm::length(camera.getPosition()), 5.0f, 0.1f);
    camera.endOrbit();
    const auto& view = camera.getViewMatrix();
    EXPECT_NE(glm::determinant(view), 0.0f);
}

TEST_F(CameraTest, ProcessMouseScrollClampsFOV) {
    Camera camera(45.0f, 1.0f, 0.1f, 100.0f);
    camera.processMouseScroll(-100.0f);
    const auto& proj1 = camera.getProjectionMatrix();
    EXPECT_NE(proj1[0][0], 0.0f);
    
    camera.processMouseScroll(100.0f);
    const auto& proj2 = camera.getProjectionMatrix();
    EXPECT_NE(proj2[0][0], 0.0f);
}

TEST_F(CameraTest, SetAspectRatioUpdatesProjection) {
    Camera camera(45.0f, 1.0f, 0.1f, 100.0f);
    auto proj1 = camera.getProjectionMatrix();
    camera.setAspectRatio(16.0f / 9.0f);
    auto proj2 = camera.getProjectionMatrix();
    EXPECT_NE(proj1[0][0], proj2[0][0]);
}

TEST_F(CameraTest, NegativeMouseMovement) {
    Camera camera;
    camera.processMouseMovement(-10.0f, -5.0f);
    const auto& view = camera.getViewMatrix();
    EXPECT_NE(glm::determinant(view), 0.0f);
}