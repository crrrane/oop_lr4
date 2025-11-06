#pragma once
#include "figure.h"
#include <cmath>
#include <vector>

template <Scalar T>
class Trapezoid : public Figure<T> {
public:
    Trapezoid() {
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
        this->vertices.push_back(std::make_unique<Point<T>>(0, 0));
    }
    
    Trapezoid(T x1, T y1, T x2, T y2, T x3, T y3, T x4, T y4) {
        this->vertices.push_back(std::make_unique<Point<T>>(x1, y1));
        this->vertices.push_back(std::make_unique<Point<T>>(x2, y2));
        this->vertices.push_back(std::make_unique<Point<T>>(x3, y3));
        this->vertices.push_back(std::make_unique<Point<T>>(x4, y4));
    }

    Trapezoid(const Trapezoid& other) {
        for (const auto& vertex : other.vertices) {
            this->vertices.push_back(std::make_unique<Point<T>>(*vertex));
        }
    }

    Trapezoid& operator=(const Trapezoid& other) {
        if (this != &other) {
            this->vertices.clear();
            for (const auto& vertex : other.vertices) {
                this->vertices.push_back(std::make_unique<Point<T>>(*vertex));
            }
        }
        return *this;
    }

    Point<T> geometricCenter() const override {
        T sumX = 0, sumY = 0;
        for (const auto& vertex : this->vertices) {
            sumX += vertex->getX();
            sumY += vertex->getY();
        }
        return Point<T>(sumX / 4, sumY / 4);
    }

    double area() const override {
        const auto& v = this->vertices;

        double area = 0.0;
        
        for (size_t i = 0; i < 4; ++i) {
            size_t next = (i + 1) % 4;
            area += v[i]->getX() * v[next]->getY();
            area -= v[next]->getX() * v[i]->getY();
        }
        
        return std::abs(area) / 2.0;
    }

    void printVertices(std::ostream& os) const override {
        os << "Trapezoid vertices: ";
        for (const auto& vertex : this->vertices) {
            os << *vertex << " ";
        }
    }
};