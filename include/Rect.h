#ifndef RECT_H
#define RECT_H
#include  "Vec2.h"

class Rect {
    public:
        float x;
        float y;
        float w;
        float h;

        Rect();
        Rect(float x, float y, float w, float h);
        ~Rect();
        Vec2 GetCenter() const;
        
};

#endif