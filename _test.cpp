#include <gtest/gtest.h>
#include "array.h"
#include "rectangle.h"
#include "trapezoid.h"
#include "rhombus.h"
#include <sstream>
#include <cmath>
#include <memory>
#include <stdexcept>

TEST(PointTest, ConstructorAndGetters) {
    Point<double> p(3.5, 2.7);
    EXPECT_DOUBLE_EQ(p.getX(), 3.5);
    EXPECT_DOUBLE_EQ(p.getY(), 2.7);
}

TEST(PointTest, DefaultConstructor) {
    Point<int> p;
    EXPECT_EQ(p.getX(), 0);
    EXPECT_EQ(p.getY(), 0);
}

TEST(PointTest, OutputOperator) {
    Point<double> p(1.5, 2.5);
    std::stringstream ss;
    ss << p;
    EXPECT_EQ(ss.str(), "(1.5, 2.5)");
}

TEST(PointTest, EqualityOperator) {
    Point<int> p1(1, 2);
    Point<int> p2(1, 2);
    Point<int> p3(3, 4);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(PointTest, AdditionOperator) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2(3.0, 4.0);
    Point<double> result = p1 + p2;
    
    EXPECT_DOUBLE_EQ(result.getX(), 4.0);
    EXPECT_DOUBLE_EQ(result.getY(), 6.0);
}

TEST(PointTest, DivisionOperator) {
    Point<double> p(6.0, 8.0);
    Point<double> result = p / 2.0;
    
    EXPECT_DOUBLE_EQ(result.getX(), 3.0);
    EXPECT_DOUBLE_EQ(result.getY(), 4.0);
}

TEST(RectangleTest, ConstructorAndArea) {
    Rectangle<double> rect(0, 0, 4, 3);
    EXPECT_DOUBLE_EQ(rect.area(), 12.0);
}

TEST(RectangleTest, GeometricCenter) {
    Rectangle<double> rect(1, 1, 4, 2);
    Point<double> center = rect.geometricCenter();
    
    EXPECT_DOUBLE_EQ(center.getX(), 3.0);
    EXPECT_DOUBLE_EQ(center.getY(), 2.0);
}

TEST(RectangleTest, OutputOperator) {
    Rectangle<double> rect(0, 0, 2, 1);
    std::stringstream ss;
    ss << rect;
    
    EXPECT_TRUE(ss.str().find("Rectangle vertices: (0, 0) (2, 0) (2, 1) (0, 1)") != std::string::npos);
    EXPECT_TRUE(ss.str().find("Center: (1, 0.5)") != std::string::npos);
    EXPECT_TRUE(ss.str().find("Area: 2") != std::string::npos);
}

TEST(RectangleTest, EqualityOperator) {
    Rectangle<double> rect1(0, 0, 2, 2);
    Rectangle<double> rect2(0, 0, 2, 2);
    Rectangle<double> rect3(1, 1, 2, 2);
    
    EXPECT_TRUE(rect1 == rect2);
    EXPECT_FALSE(rect1 == rect3);
}

TEST(RectangleTest, CopyConstructor) {
    Rectangle<double> rect1(0, 0, 3, 4);
    Rectangle<double> rect2(rect1);
    
    EXPECT_TRUE(rect1 == rect2);
    EXPECT_DOUBLE_EQ(rect2.area(), 12.0);
}

TEST(RectangleTest, CopyAssignment) {
    Rectangle<double> rect1(0, 0, 2, 3);
    Rectangle<double> rect2(1, 1, 4, 5);
    
    rect2 = rect1;
    
    EXPECT_TRUE(rect1 == rect2);
    EXPECT_DOUBLE_EQ(rect2.area(), 6.0);
}

TEST(RhombusTest, ConstructorAndArea) {
    Rhombus<double> rhomb(0, 0, 6, 4);
    EXPECT_DOUBLE_EQ(rhomb.area(), 12.0);
}

TEST(RhombusTest, GeometricCenter) {
    Rhombus<double> rhomb(2, 3, 4, 6);
    Point<double> center = rhomb.geometricCenter();
    
    EXPECT_DOUBLE_EQ(center.getX(), 2.0);
    EXPECT_DOUBLE_EQ(center.getY(), 3.0);
}

TEST(RhombusTest, OutputOperator) {
    Rhombus<double> rhomb(0, 0, 4, 2);
    std::stringstream ss;
    ss << rhomb;
    
    EXPECT_TRUE(ss.str().find("Rhombus vertices: (0, 1) (2, 0) (0, -1) (-2, 0)") != std::string::npos);
    EXPECT_TRUE(ss.str().find("Center: (0, 0)") != std::string::npos);
    EXPECT_TRUE(ss.str().find("Area: 4") != std::string::npos);
}

TEST(RhombusTest, EqualityOperator) {
    Rhombus<double> rhomb1(0, 0, 4, 6);
    Rhombus<double> rhomb2(0, 0, 4, 6);
    Rhombus<double> rhomb3(1, 1, 4, 6);
    
    EXPECT_TRUE(rhomb1 == rhomb2);
    EXPECT_FALSE(rhomb1 == rhomb3);
}

TEST(TrapezoidTest, ConstructorAndArea) {
    Trapezoid<double> trap(0, 0, 3, 0, 4, 2, 1, 2);
    double area = trap.area();
    EXPECT_NEAR(area, 6.0, 1e-6);
}

TEST(TrapezoidTest, GeometricCenter) {
    Trapezoid<double> trap(0, 0, 4, 0, 3, 3, 1, 3);
    Point<double> center = trap.geometricCenter();
    
    EXPECT_NEAR(center.getX(), 2.0, 1e-6);
    EXPECT_NEAR(center.getY(), 1.5, 1e-6);
}

TEST(TrapezoidTest, OutputOperator) {
    Trapezoid<double> trap(0, 0, 2, 0, 3, 1, 1, 1);
    std::stringstream ss;
    ss << trap;
    
    EXPECT_TRUE(ss.str().find("Trapezoid vertices: (0, 0) (2, 0) (3, 1) (1, 1)") != std::string::npos);
}

TEST(TrapezoidTest, EqualityOperator) {
    Trapezoid<double> trap1(0, 0, 2, 0, 3, 1, 1, 1);
    Trapezoid<double> trap2(0, 0, 2, 0, 3, 1, 1, 1);
    Trapezoid<double> trap3(1, 1, 3, 1, 4, 2, 2, 2);
    
    EXPECT_TRUE(trap1 == trap2);
    EXPECT_FALSE(trap1 == trap3);
}

TEST(FigureTest, DoubleConversion) {
    Rectangle<double> rect(0, 0, 3, 4);
    double area = static_cast<double>(rect);
    EXPECT_DOUBLE_EQ(area, 12.0);
}

TEST(FigureTest, Polymorphism) {
    std::shared_ptr<Figure<double>> rect = std::make_shared<Rectangle<double>>(0, 0, 3, 4);
    std::shared_ptr<Figure<double>> rhomb = std::make_shared<Rhombus<double>>(0, 0, 6, 4);
    std::shared_ptr<Figure<double>> trap = std::make_shared<Trapezoid<double>>(0, 0, 3, 0, 4, 2, 1, 2);
    
    EXPECT_DOUBLE_EQ(rect->area(), 12.0);
    EXPECT_DOUBLE_EQ(rhomb->area(), 12.0);
    EXPECT_NEAR(trap->area(), 6.0, 1e-6);
    
    Point<double> rectCenter = rect->geometricCenter();
    Point<double> rhombCenter = rhomb->geometricCenter();
    Point<double> trapCenter = trap->geometricCenter();
    
    EXPECT_DOUBLE_EQ(rectCenter.getX(), 1.5);
    EXPECT_DOUBLE_EQ(rectCenter.getY(), 2.0);
    EXPECT_DOUBLE_EQ(rhombCenter.getX(), 0.0);
    EXPECT_DOUBLE_EQ(rhombCenter.getY(), 0.0);
}

TEST(ArrayTest, DefaultConstructor) {
    Array<int> arr;
    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.capacity(), 0);
}

TEST(ArrayTest, InitializerListConstructor) {
    Array<int> arr = {1, 2, 3, 4, 5};
    EXPECT_EQ(arr.size(), 5);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[4], 5);
}

TEST(ArrayTest, PushBack) {
    Array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(ArrayTest, Remove) {
    Array<int> arr = {1, 2, 3, 4, 5};
    arr.remove(2);
    
    EXPECT_EQ(arr.size(), 4);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 4);
    EXPECT_EQ(arr[3], 5);
}

TEST(ArrayTest, CopyConstructor) {
    Array<int> arr1 = {1, 2, 3};
    Array<int> arr2(arr1);
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
}

TEST(ArrayTest, MoveConstructor) {
    Array<int> arr1 = {1, 2, 3};
    Array<int> arr2(std::move(arr1));
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
    EXPECT_EQ(arr1.size(), 0);
}

TEST(ArrayTest, CopyAssignment) {
    Array<int> arr1 = {1, 2, 3};
    Array<int> arr2 = {4, 5};
    
    arr2 = arr1;
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
}

TEST(ArrayTest, MoveAssignment) {
    Array<int> arr1 = {1, 2, 3};
    Array<int> arr2 = {4, 5};
    
    arr2 = std::move(arr1);
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
    EXPECT_EQ(arr1.size(), 0);
}

TEST(ArrayTest, Reserve) {
    Array<int> arr;
    arr.reserve(10);
    
    EXPECT_GE(arr.capacity(), 10);
    EXPECT_EQ(arr.size(), 0);
}

TEST(ArrayTest, WithFigures) {
    Array<std::shared_ptr<Figure<double>>> figures;
    figures.push_back(std::make_shared<Rectangle<double>>(0, 0, 2, 3));
    figures.push_back(std::make_shared<Rhombus<double>>(0, 0, 4, 6));
    figures.push_back(std::make_shared<Trapezoid<double>>(0, 0, 3, 0, 4, 2, 1, 2));
    
    EXPECT_EQ(figures.size(), 3);
    EXPECT_NEAR(figures[0]->area(), 6.0, 1e-6);
    EXPECT_NEAR(figures[1]->area(), 12.0, 1e-6);
    EXPECT_NEAR(figures[2]->area(), 6.0, 1e-6); 
}

TEST(ArrayTest, RemoveFigure) {
    Array<std::shared_ptr<Figure<double>>> figures;
    figures.push_back(std::make_shared<Rectangle<double>>(0, 0, 2, 3));
    figures.push_back(std::make_shared<Rhombus<double>>(0, 0, 4, 6)); 
    figures.push_back(std::make_shared<Trapezoid<double>>(0, 0, 3, 0, 4, 2, 1, 2)); 
    
    figures.remove(1);
    EXPECT_EQ(figures.size(), 2);
    EXPECT_NEAR(figures[0]->area(), 6.0, 1e-6);
    EXPECT_NEAR(figures[1]->area(), 6.0, 1e-6);
}

TEST(ArrayTest, TotalAreaCalculation) {
    Array<std::shared_ptr<Figure<double>>> figures;
    figures.push_back(std::make_shared<Rectangle<double>>(0, 0, 2, 3));
    figures.push_back(std::make_shared<Rhombus<double>>(0, 0, 4, 6)); 
    figures.push_back(std::make_shared<Trapezoid<double>>(0, 0, 3, 0, 4, 2, 1, 2));
    
    double totalArea = 0;
    for (size_t i = 0; i < figures.size(); ++i) {
        totalArea += figures[i]->area();
    }
    
    EXPECT_NEAR(totalArea, 24.0, 1e-6);
}

TEST(ArrayTest, DifferentTypes) {
    Array<Rectangle<double>> rectangles;
    rectangles.push_back(Rectangle<double>(0, 0, 2, 3));
    rectangles.push_back(Rectangle<double>(1, 1, 4, 5));
    
    EXPECT_EQ(rectangles.size(), 2);
    EXPECT_DOUBLE_EQ(rectangles[0].area(), 6.0);
    EXPECT_DOUBLE_EQ(rectangles[1].area(), 20.0);
}

TEST(ArrayTest, WithIntFigures) {
    Array<std::shared_ptr<Figure<int>>> figures;
    figures.push_back(std::make_shared<Rectangle<int>>(0, 0, 2, 3));
    figures.push_back(std::make_shared<Rhombus<int>>(0, 0, 4, 6));
    
    EXPECT_EQ(figures.size(), 2);
    EXPECT_DOUBLE_EQ(figures[0]->area(), 6.0);
    EXPECT_DOUBLE_EQ(figures[1]->area(), 12.0);
}

TEST(ArrayTest, BoundsCheck) {
    Array<int> arr = {1, 2, 3};
    
    EXPECT_DEATH(arr[5], ".*");
}

TEST(ArrayTest, RemoveOutOfBounds) {
    Array<int> arr = {1, 2, 3};
  
    EXPECT_DEATH(arr.remove(5), ".*");
}

TEST(ConceptTest, ScalarConcept) {
    Point<int> p1;
    Point<double> p2;
    Point<float> p3;
    
    SUCCEED();
}

TEST(ConceptTest, ArrayableConcept) {
    Array<int> arr1;
    Array<double> arr2;
    Array<std::shared_ptr<Figure<double>>> arr3;
    
    SUCCEED();
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}