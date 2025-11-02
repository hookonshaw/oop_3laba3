#include <gtest/gtest.h>
#include <sstream>

#include "figure.h"
#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"

// Тесты для Square
TEST(SquareTest, DefaultConstructor) {
    Square square;
    EXPECT_NEAR(square.area(), 4.0, 0.001);
}

TEST(SquareTest, ParameterizedConstructor) {
    Square square(Point(0,0), Point(2,0), Point(2,2), Point(0,2));
    EXPECT_NEAR(square.area(), 4.0, 0.001);
}

TEST(SquareTest, AreaCalculation) {
    Square square(Point(0,0), Point(3,0), Point(3,3), Point(0,3));
    EXPECT_NEAR(square.area(), 9.0, 0.001);
}

TEST(SquareTest, CenterCalculation) {
    Square square(Point(0,0), Point(4,0), Point(4,4), Point(0,4));
    Point center = square.center();
    EXPECT_EQ(center.x, 2);
    EXPECT_EQ(center.y, 2);
}

TEST(SquareTest, ReadMethod) {
    Square square;
    std::stringstream ss("0 0 2 0 2 2 0 2");
    square.read(ss);
    
    EXPECT_NEAR(square.area(), 4.0, 0.001);
}

TEST(SquareTest, WriteMethod) {
    Square square;
    std::stringstream ss;
    square.write(ss);
    
    std::string output = ss.str();
    EXPECT_FALSE(output.empty());
    EXPECT_NE(output.find("Square"), std::string::npos);
}

// Тесты для Rectangle
TEST(RectangleTest, DefaultConstructor) {
    Rectangle rect;
    EXPECT_NEAR(rect.area(), 8.0, 0.001);
}

TEST(RectangleTest, AreaCalculation) {
    Rectangle rect(Point(0,0), Point(5,0), Point(5,3), Point(0,3));
    EXPECT_NEAR(rect.area(), 15.0, 0.001);
}

TEST(RectangleTest, CenterCalculation) {
    Rectangle rect(Point(0,0), Point(6,0), Point(6,4), Point(0,4));
    Point center = rect.center();
    EXPECT_EQ(center.x, 3);
    EXPECT_EQ(center.y, 2);
}

TEST(RectangleTest, ReadWriteMethods) {
    Rectangle rect;
    std::stringstream ss_in("1 1 4 1 4 3 1 3");
    rect.read(ss_in);
    
    std::stringstream ss_out;
    rect.write(ss_out);
    
    EXPECT_NEAR(rect.area(), 6.0, 0.001);
    EXPECT_NE(ss_out.str().find("Rectangle"), std::string::npos);
}

// Тесты для Trapezoid
TEST(TrapezoidTest, DefaultConstructor) {
    Trapezoid trap;
    double area = trap.area();
    EXPECT_GT(area, 0.0);
}

TEST(TrapezoidTest, AreaCalculation) {
    Trapezoid trap(Point(0,0), Point(4,0), Point(3,2), Point(1,2));
    double area = trap.area();
    EXPECT_GT(area, 0.0);
    EXPECT_LT(area, 10.0);
}

TEST(TrapezoidTest, CenterCalculation) {
    Trapezoid trap;
    Point center = trap.center();
    EXPECT_GT(center.x, 0);
    EXPECT_GT(center.y, 0);
}

TEST(TrapezoidTest, ReadWriteMethods) {
    Trapezoid trap;
    std::stringstream ss_in("0 0 4 0 3 2 1 2");
    trap.read(ss_in);
    
    std::stringstream ss_out;
    trap.write(ss_out);
    
    EXPECT_GT(trap.area(), 0.0);
    EXPECT_NE(ss_out.str().find("Trapezoid"), std::string::npos);
}

// Тесты полиморфизма
TEST(PolymorphismTest, BaseClassPointer) {
    Figure* square = new Square();
    Figure* rectangle = new Rectangle();
    Figure* trapezoid = new Trapezoid();
    
    EXPECT_GT(square->area(), 0.0);
    EXPECT_GT(rectangle->area(), 0.0);
    EXPECT_GT(trapezoid->area(), 0.0);
    
    Point center1 = square->center();
    Point center2 = rectangle->center();
    Point center3 = trapezoid->center();
    
    EXPECT_TRUE(center1.x >= 0 && center1.y >= 0);
    EXPECT_TRUE(center2.x >= 0 && center2.y >= 0);
    EXPECT_TRUE(center3.x >= 0 && center3.y >= 0);
    
    delete square;
    delete rectangle;
    delete trapezoid;
}

TEST(PolymorphismTest, VirtualMethods) {
    Square square;
    Rectangle rectangle;
    Trapezoid trapezoid;
    
    Figure* fig1 = &square;
    Figure* fig2 = &rectangle;
    Figure* fig3 = &trapezoid;
    
    EXPECT_NEAR(fig1->area(), 4.0, 0.001);
    EXPECT_NEAR(fig2->area(), 8.0, 0.001);
    EXPECT_GT(fig3->area(), 0.0);
    
    Point c1 = fig1->center();
    Point c2 = fig2->center();
    Point c3 = fig3->center();
    
    EXPECT_TRUE(c1.x >= 0 && c1.y >= 0);
    EXPECT_TRUE(c2.x >= 0 && c2.y >= 0);
    EXPECT_TRUE(c3.x >= 0 && c3.y >= 0);
}

// Тест оператора приведения к double
TEST(ConversionTest, DoubleConversion) {
    Square square;
    Rectangle rectangle;
    
    double area1 = static_cast<double>(square);
    double area2 = static_cast<double>(rectangle);
    
    EXPECT_NEAR(area1, 4.0, 0.001);
    EXPECT_NEAR(area2, 8.0, 0.001);
}

// Тест операторов ввода/вывода для Figure
TEST(FigureIOTest, InputOperator) {
    Square square;
    std::stringstream ss("0 0 1 0 1 1 0 1");
    ss >> square;
    
    EXPECT_NEAR(square.area(), 1.0, 0.001);
}

TEST(FigureIOTest, OutputOperator) {
    Square square;
    std::stringstream ss;
    ss << square;
    
    EXPECT_FALSE(ss.str().empty());
    EXPECT_NE(ss.str().find("Square"), std::string::npos);
}