#include <gtest/gtest.h>
#include "flower.h"

TEST(FlowerTest, GeneratesGeometry) {
    Flower flower(8, 16, 1.0f, 0.5f);
    EXPECT_GT(flower.getVertexCount(), 0);
    EXPECT_GT(flower.getIndexCount(), 0);
}