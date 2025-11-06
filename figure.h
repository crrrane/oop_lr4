#pragma once
#include "point.h"
#include <memory>
#include <vector>
#include <iostream>

template <Scalar T>
class Figure {
protected:
    std::vector<std::unique_ptr<Point<T>>> vertices;

public:
    Figure() = default;
    
    Figure(const Figure& other) {
        for (const auto& vertex : other.vertices) {
            vertices.push_back(std::make_unique<Point<T>>(*vertex));
        }
    }
    
    Figure& operator=(const Figure& other) {
        if (this != &other) {
            vertices.clear();
            for (const auto& vertex : other.vertices) {
                vertices.push_back(std::make_unique<Point<T>>(*vertex));
            }
        }
        return *this;
    }
    
    virtual ~Figure() = default;

    virtual Point<T> geometricCenter() const = 0;
    virtual double area() const = 0;
    virtual void printVertices(std::ostream& os) const = 0;
    virtual operator double() const { return area(); }

    size_t getVertexCount() const { return vertices.size(); }
    Point<T> getVertex(size_t index) const { 
        return *vertices[index]; 
    }

    friend std::ostream& operator<<(std::ostream& os, const Figure& fig) {
        fig.printVertices(os);
        os << " | Center: " << fig.geometricCenter() << " | Area: " << fig.area();
        return os;
    }

    bool operator==(const Figure& other) const {
        if (vertices.size() != other.vertices.size()) return false;
        for (size_t i = 0; i < vertices.size(); ++i) {
            if (!(*vertices[i] == *other.vertices[i])) return false;
        }
        return true;
    }
};