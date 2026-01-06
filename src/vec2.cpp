#include "include/vec2.hpp"

// ----------------------- Vec2 operators ----------------------- //

Vec2 Vec2::operator+(const Vec2 &other) const {
    return {x + other.x, y + other.y};
}

Vec2 Vec2::operator-(const Vec2 &other) const {
    return {x - other.x, y - other.y};
}

Vec2 Vec2::operator*(const Vec2 &other) const {
    return {x * other.x, y * other.y};
}

Vec2 Vec2::operator/(const Vec2 &other) const {
    if (other.x == 0 || other.y == 0) {
        throw std::runtime_error("Division by zero in Vec2 operator/");
    }
    return {x / other.x, y / other.y};
}


// ----------------------- Vec2 incremental operators ----------------------- //

Vec2& Vec2::operator+=(const Vec2 &other) {
    x += other.x;
    y += other.y;
    return *this;
}

Vec2& Vec2::operator-=(const Vec2 &other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

Vec2& Vec2::operator*=(const Vec2 &other) {
    x *= other.x;
    y *= other.y;
    return *this;
}

Vec2& Vec2::operator/=(const Vec2 &other) {
    if (other.x == 0 || other.y == 0) {
        throw std::runtime_error("Division by zero in Vec2 operator/=");
    }
    x /= other.x;
    y /= other.y;
    return *this;
}

// ----------------------- Vec2 to float operators ----------------------- //

Vec2 Vec2::operator+(const float scalar) const {
    return {x + scalar, y + scalar};
}

Vec2 Vec2::operator-(const float scalar) const {
    return {x - scalar, y - scalar};
}

Vec2 Vec2::operator*(const float scalar) const {
    return {x * scalar, y * scalar};
}

Vec2 Vec2::operator/(const float scalar) const {
    if (scalar == 0) {
        throw std::runtime_error("Division by zero in Vec2 operator/");
    }
    return {x / scalar, y / scalar};
}

// ----------------------- Vec2 to float incremental operators ----------------------- //

Vec2& Vec2::operator+=(const float scalar) {
    x += scalar;
    y += scalar;
    return *this;
}

Vec2& Vec2::operator-=(const float scalar) {
    x -= scalar;
    y -= scalar;
    return *this;
}

Vec2& Vec2::operator*=(const float scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

Vec2& Vec2::operator/=(const float scalar) {
    if (scalar == 0) {
        throw std::runtime_error("Division by zero in Vec2 operator/=");
    }
    x /= scalar;
    y /= scalar;
    return *this;
}


// ----------------------- Vec2 special methods ----------------------- //

float Vec2::length() const {
    return std::sqrt(x * x + y * y);
}

float Vec2::distance(const Vec2 &other) const {
    return (*this - other).length();
}   

float Vec2::dot(const Vec2 &other) const {
    return x * other.x + y * other.y;
}

Vec2 Vec2::normalize() const {
    float len = length();
    if (len == 0) {
        throw std::runtime_error("Cannot normalize a zero-length vector");
    }
    return (*this) / len;
}

// ----------------------- Vec2 static methods ----------------------- //

Vec2 Vec2::min(Vec2 a, Vec2 b) {

}

Vec2 Vec2::max(Vec2 a, Vec2 b) {
    
}
