#pragma once

#include <stdexcept>
#include <cmath>

struct Vec2 {
   float x;
   float y;

   Vec2() : x(0), y(0) {}
   Vec2(float x, float y) : x(x), y(y) {}

   // Vec2 special methods
   float distance(const Vec2 &other) const;
   float dot(const Vec2 &other) const;
   Vec2 normalize() const;
   float length() const;

   //added
   static Vec2 min(Vec2 a, Vec2 b);
   static Vec2 max(Vec2 a, Vec2 b);

   // operators Vec2 to Vec2 overloading  
   Vec2 operator+(const Vec2 &other) const;
   Vec2 operator-(const Vec2 &other) const;
   Vec2 operator*(const Vec2 &other) const;
   Vec2 operator/(const Vec2 &other) const;

   Vec2& operator+=(const Vec2 &other);
   Vec2& operator-=(const Vec2 &other);
   Vec2& operator*=(const Vec2 &other);
   Vec2& operator/=(const Vec2 &other);

   // operators Vec2 to float overloading
   Vec2 operator+(const float scalar) const;
   Vec2 operator-(const float scalar) const;
   Vec2 operator*(const float scalar) const;
   Vec2 operator/(const float scalar) const;

   Vec2& operator+=(const float scalar);
   Vec2& operator-=(const float scalar);
   Vec2& operator*=(const float scalar);
   Vec2& operator/=(const float scalar);
};