#pragma once
#include "figure.h"

template <Scalar T>
class Rectangle : public Figure<T> {
private:
    T width, height;

public:
    Rectangle() : width(0), height(0) {
        // Создаем прямоугольник с нулевыми размерами
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
    }
    
    Rectangle(T x, T y, T width, T height) : width(width), height(height) {
        this->vertices.push_back(std::make_unique<Point<T>>(x, y));
        this->vertices.push_back(std::make_unique<Point<T>>(x + width, y));
        this->vertices.push_back(std::make_unique<Point<T>>(x + width, y + height));
        this->vertices.push_back(std::make_unique<Point<T>>(x, y + height));
    }

    Rectangle(const Rectangle& other) : width(other.width), height(other.height) {
        for (const auto& vertex : other.vertices) {
            this->vertices.push_back(std::make_unique<Point<T>>(*vertex));
        }
    }

    Rectangle& operator=(const Rectangle& other) {
        if (this != &other) {
            width = other.width;
            height = other.height;
            this->vertices.clear();
            for (const auto& vertex : other.vertices) {
                this->vertices.push_back(std::make_unique<Point<T>>(*vertex));
            }
        }
        return *this;
    }

    Point<T> geometricCenter() const override {
        T centerX = this->vertices[0]->getX() + width / 2;
        T centerY = this->vertices[0]->getY() + height / 2;
        return Point<T>(centerX, centerY);
    }

    double area() const override {
        return static_cast<double>(width * height);
    }

    void printVertices(std::ostream& os) const override {
        os << "Rectangle vertices: ";
        for (const auto& vertex : this->vertices) {
            os << *vertex << " ";
        }
    }
};