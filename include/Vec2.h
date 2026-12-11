#pragma once

class Vec2 {
    public:
        float x;
        float y;

        Vec2();
        Vec2(float x, float y);
        ~Vec2();
        Vec2 operator+(const Vec2& other); // operator overloading  
        Vec2 operator-(const Vec2& other);
        Vec2 operator*(float scalar); // vetor de escala

};