#include <gtest/gtest.h>
#include <sstream>

#include "Point.h"

TEST(PointTest, DefaultConstructor) {
    Point p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point p(5, 10);
    EXPECT_EQ(p.x, 5);
    EXPECT_EQ(p.y, 10);
}

TEST(PointTest, EqualityOperator) {
    Point p1(1, 2);
    Point p2(1, 2);
    Point p3(3, 4);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(PointTest, InequalityOperator) {
    Point p1(1, 2);
    Point p2(3, 4);
    
    EXPECT_TRUE(p1 != p2);
    EXPECT_FALSE(p1 != p1);
}

TEST(PointTest, OutputOperator) {
    Point p(7, 8);
    std::stringstream ss;
    ss << p;
    EXPECT_EQ(ss.str(), "(7,8)");
}

TEST(PointTest, InputOperator) {
    Point p;
    std::stringstream ss("15 20");
    ss >> p;
    
    EXPECT_EQ(p.x, 15);
    EXPECT_EQ(p.y, 20);
}

TEST(PointTest, CopyBehavior) {
    Point p1(3, 4);
    Point p2 = p1;
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_EQ(p1.x, p2.x);
    EXPECT_EQ(p1.y, p2.y);
}