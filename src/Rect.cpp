#include "Rect.h"
#include "Vec2.h"

Rect::Rect() : x(0), y(0), w(0), h(0) {}

Rect::Rect(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}

Rect::~Rect() {}

Vec2::Vec2() : x(0), y(0) {}

Vec2::Vec2(float x, float y) : x(x), y(y) {}

Vec2::~Vec2() {}

Vec2 Vec2::operator+(const Vec2& other)
{
    return Vec2(x + other.x, y + other.y);
}

Vec2 Vec2::operator-(const Vec2& other)
{
    return Vec2(x - other.x, y - other.y);
}

Vec2 Vec2::operator*(float scalar)
{
    return Vec2(x * scalar, y * scalar);
}