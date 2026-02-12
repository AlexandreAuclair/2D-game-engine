#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "Vector2D.h"

class Transform
{
public:
    Vector2D localScale;
    Vector2D position;

public:
    Transform(float x=0, float y=0, float sx=1, float sy=2) { position.X = x; position.Y = y; localScale.X = sx; localScale.Y = sy;}

    //affiche la valeur du transform
    void Log(std::string msg = "")
    {
        std::cout << msg << "(X Y) = (" << position.X << " " << position.Y << ")\n";
    }

    inline void TranslateX(float x) { position.X += x; }
    inline void TranslateY(float y) { position.Y += y; }
    inline void Translate(Vector2D v) {position.X += v.X; position.Y += v.Y; }
    inline void Scale(Vector2D v) {localScale.X += v.X; localScale.Y += v.Y; }
    inline void ScaleX(float x) { localScale.X += x; }
    inline void ScaleY(float y) { localScale.Y += y; }

};

#endif // TRANSFORM_H