#pragma once
#include "figure.h"

template <Scalar T>
class Rhombus : public Figure<T> {
private:
    T diagonal1, diagonal2;
    Point<T> center;

public:
    Rhombus() : diagonal1(0), diagonal2(0), center(0, 0) {
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
    }
    
    Rhombus(T centerX, T centerY, T d1, T d2) : diagonal1(d1), diagonal2(d2), center(centerX, centerY) {
        this->vertices.push_back(std::make_unique<Point<T>>(centerX, centerY + d2/2));
        this->vertices.push_back(std::make_unique<Point<T>>(centerX + d1/2, centerY));
        this->vertices.push_back(std::make_unique<Point<T>>(centerX, centerY - d2/2));
        this->vertices.push_back(std::make_unique<Point<T>>(centerX - d1/2, centerY));
    }

    Rhombus(const Rhombus& other) : diagonal1(other.diagonal1), diagonal2(other.diagonal2), center(other.center) {
        for (const auto& vertex : other.vertices) {
            this->vertices.push_back(std::make_unique<Point<T>>(*vertex));
        }
    }

    Rhombus& operator=(const Rhombus& other) {
        if (this != &other) {
            diagonal1 = other.diagonal1;
            diagonal2 = other.diagonal2;
            center = other.center;
            this->vertices.clear();
            for (const auto& vertex : other.vertices) {
                this->vertices.push_back(std::make_unique<Point<T>>(*vertex));
            }
        }
        return *this;
    }

    Point<T> geometricCenter() const override {
        return center;
    }

    double area() const override {
        return static_cast<double>(diagonal1 * diagonal2) / 2.0;
    }

    void printVertices(std::ostream& os) const override {
        os << "Rhombus vertices: ";
        for (const auto& vertex : this->vertices) {
            os << *vertex << " ";
        }
    }
};