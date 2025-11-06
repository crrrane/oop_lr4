#pragma once
#include <concepts>
#include <memory>
#include <iostream>

template <class T>
concept Scalar = std::is_scalar_v<T>;

template <Scalar T>
class Point {
private:
    T x, y;

public:
    Point() : x(0), y(0) {}
    Point(T x, T y) : x(x), y(y) {}

    T getX() const { return x; }
    T getY() const { return y; }

    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

    Point operator+(const Point& other) const {
        return Point(x + other.x, y + other.y);
    }

    Point operator/(T divisor) const {
        return Point(x / divisor, y / divisor);
    }
};