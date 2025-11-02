#include <gtest/gtest.h>

#include "vector_Points.h"
#include "vector-figure.h"
#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"

// Тесты для VectorPoints
TEST(VectorPointsTest, DefaultConstructor) {
    VectorPoints vp;
    EXPECT_EQ(vp.length(), 0);
    EXPECT_TRUE(vp.IsEmpty());
}

TEST(VectorPointsTest, PushBack) {
    VectorPoints vp;
    vp.push_back(Point(1, 1));
    vp.push_back(Point(2, 2));
    
    EXPECT_EQ(vp.length(), 2);
    EXPECT_FALSE(vp.IsEmpty());
}

TEST(VectorPointsTest, ElementAccess) {
    VectorPoints vp;
    vp.push_back(Point(1, 2));
    vp.push_back(Point(3, 4));
    
    EXPECT_EQ(vp[0].x, 1);
    EXPECT_EQ(vp[0].y, 2);
    EXPECT_EQ(vp[1].x, 3);
    EXPECT_EQ(vp[1].y, 4);
}

TEST(VectorPointsTest, CleanMethod) {
    VectorPoints vp;
    vp.push_back(Point(1, 1));
    vp.push_back(Point(2, 2));
    vp.clean();
    
    EXPECT_EQ(vp.length(), 0);
    EXPECT_TRUE(vp.IsEmpty());
}

TEST(VectorPointsTest, SetMethod) {
    VectorPoints vp;
    vp.push_back(Point(1, 1));
    vp.push_back(Point(2, 2));
    
    vp.set(0, Point(9, 9));
    EXPECT_EQ(vp[0].x, 9);
    EXPECT_EQ(vp[0].y, 9);
    EXPECT_EQ(vp[1].x, 2);
    EXPECT_EQ(vp[1].y, 2);
}

TEST(VectorPointsTest, PopBack) {
    VectorPoints vp;
    vp.push_back(Point(1, 1));
    vp.push_back(Point(2, 2));
    
    vp.pop_back();
    EXPECT_EQ(vp.length(), 1);
    EXPECT_EQ(vp[0].x, 1);
    EXPECT_EQ(vp[0].y, 1);
}

TEST(VectorPointsTest, CopyConstructor) {
    VectorPoints vp1;
    vp1.push_back(Point(1, 2));
    vp1.push_back(Point(3, 4));
    
    VectorPoints vp2(vp1);
    EXPECT_EQ(vp2.length(), 2);
    EXPECT_EQ(vp2[0].x, 1);
    EXPECT_EQ(vp2[0].y, 2);
    EXPECT_EQ(vp2[1].x, 3);
    EXPECT_EQ(vp2[1].y, 4);
}

// Тесты для VectorFigure
TEST(VectorFigureTest, DefaultConstructor) {
    VectorFigure vf;
    EXPECT_EQ(vf.length(), 0);
    EXPECT_TRUE(vf.IsEmpty());
}

TEST(VectorFigureTest, PushBackFigures) {
    VectorFigure vf;
    vf.push_back(new Square());
    vf.push_back(new Rectangle());
    vf.push_back(new Trapezoid());
    
    EXPECT_EQ(vf.length(), 3);
    EXPECT_FALSE(vf.IsEmpty());
}

TEST(VectorFigureTest, TotalAreaCalculation) {
    VectorFigure vf;
    vf.push_back(new Square());    // площадь 4.0
    vf.push_back(new Rectangle()); // площадь 8.0
    
    double total = vf.all_area();
    EXPECT_NEAR(total, 12.0, 0.001);
}

TEST(VectorFigureTest, EraseFigure) {
    VectorFigure vf;
    vf.push_back(new Square());
    vf.push_back(new Rectangle());
    vf.push_back(new Trapezoid());
    
    size_t initial = vf.length();
    vf.erase(1);
    
    EXPECT_EQ(vf.length(), initial - 1);
}

TEST(VectorFigureTest, CleanMethod) {
    VectorFigure vf;
    vf.push_back(new Square());
    vf.push_back(new Rectangle());
    vf.clean();
    
    EXPECT_EQ(vf.length(), 0);
    EXPECT_TRUE(vf.IsEmpty());
}

TEST(VectorFigureTest, ElementAccess) {
    VectorFigure vf;
    vf.push_back(new Square());
    vf.push_back(new Rectangle());
    
    Figure* fig1 = vf[0];
    Figure* fig2 = vf[1];
    
    EXPECT_NE(fig1, nullptr);
    EXPECT_NE(fig2, nullptr);
    EXPECT_GT(fig1->area(), 0.0);
    EXPECT_GT(fig2->area(), 0.0);
}

TEST(VectorFigureTest, ConstElementAccess) {
    VectorFigure vf;
    vf.push_back(new Square());
    
    const VectorFigure& const_vf = vf;
    const Figure* fig = const_vf[0];
    
    EXPECT_NE(fig, nullptr);
    EXPECT_GT(fig->area(), 0.0);
}

TEST(VectorFigureTest, FigureIOInVector) {
    VectorFigure vf;
    Square* square = new Square();
    
    std::stringstream ss("0 0 2 0 2 2 0 2");
    ss >> *square;
    
    vf.push_back(square);
    EXPECT_NEAR(vf[0]->area(), 4.0, 0.001);
    
    std::stringstream ss_out;
    ss_out << *vf[0];
    EXPECT_FALSE(ss_out.str().empty());
}