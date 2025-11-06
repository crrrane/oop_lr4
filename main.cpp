#include <iostream>
#include <memory>
#include <cmath>
#include "array.h"
#include "rectangle.h"
#include "trapezoid.h"
#include "rhombus.h"

double calculateTotalArea(const Array<std::shared_ptr<Figure<double>>>& figures) {
    double total = 0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total += figures[i]->area();
    }
    return total;
}

void printAllFigures(const Array<std::shared_ptr<Figure<double>>>& figures) {
    std::cout << "\n=== All Figures ===" << std::endl;
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i << ": " << *figures[i] << std::endl;
    }
}

int main() {
    Array<std::shared_ptr<Figure<double>>> figures;

    std::cout << "=== Creating figures... ===" << std::endl;

    figures.push_back(std::make_shared<Rectangle<double>>(0, 0, 5, 3));
    figures.push_back(std::make_shared<Trapezoid<double>>(0, 0, 3, 0, 4, 2, 1, 2));
    figures.push_back(std::make_shared<Rhombus<double>>(0, 0, 6, 4));
    figures.push_back(std::make_shared<Rectangle<double>>(2, 2, 4, 2));
    figures.push_back(std::make_shared<Rhombus<double>>(5, 5, 3, 3));

    printAllFigures(figures);

    std::cout << "\nTotal area of all figures: " << calculateTotalArea(figures) << std::endl;

    std::cout << "\n=== Testing copy constructor ===" << std::endl;
    Array<std::shared_ptr<Figure<double>>> figuresCopy = figures;
    printAllFigures(figuresCopy);

    std::cout << "\n=== Testing move constructor ===" << std::endl;
    Array<std::shared_ptr<Figure<double>>> figuresMoved = std::move(figuresCopy);
    printAllFigures(figuresMoved);

    std::cout << "\n=== Removing figure at index 1 ===" << std::endl;
    figures.remove(1);
    printAllFigures(figures);

    std::cout << "\nTotal area after removal: " << calculateTotalArea(figures) << std::endl;

    std::cout << "\n=== Testing with int type ===" << std::endl;
    Array<std::shared_ptr<Figure<int>>> intFigures;
    intFigures.push_back(std::make_shared<Rectangle<int>>(0, 0, 5, 3));
    intFigures.push_back(std::make_shared<Rhombus<int>>(0, 0, 6, 4));
    
    for (size_t i = 0; i < intFigures.size(); ++i) {
        std::cout << "Int Figure " << i << ": " << *intFigures[i] << std::endl;
    }

    std::cout << "\n=== Testing Array<Rectangle<double>> ===" << std::endl;
    Array<Rectangle<double>> rectangles;
    rectangles.push_back(Rectangle<double>(1, 1, 2, 2));
    rectangles.push_back(Rectangle<double>(3, 3, 1, 1));
    
    for (size_t i = 0; i < rectangles.size(); ++i) {
        std::cout << "Rectangle " << i << ": " << rectangles[i] << std::endl;
    }
    
    std::cout << "\n=== Testing figure comparison ===" << std::endl;
    auto rect1 = std::make_shared<Rectangle<double>>(0, 0, 2, 2);
    auto rect2 = std::make_shared<Rectangle<double>>(0, 0, 2, 2);
    auto rect3 = std::make_shared<Rectangle<double>>(1, 1, 2, 2);
    
    std::cout << "rect1 == rect2: " << (*rect1 == *rect2) << std::endl;
    std::cout << "rect1 == rect3: " << (*rect1 == *rect3) << std::endl;

    std::cout << "\n=== Testing conversion to double ===" << std::endl;
    std::cout << "Area of rect1: " << static_cast<double>(*rect1) << std::endl;
    std::cout << "Area of rect2: " << static_cast<double>(*rect2) << std::endl;

    return 0;
}