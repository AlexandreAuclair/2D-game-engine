#ifndef VECTOR2D_H
#define VECTOR2D_H

#include <iostream>
#include <cmath>

class Vector2D{

public:
    float X, Y;

public:
    Vector2D(float x=0, float y=0) : X(x), Y(y) {}

    //addition
    inline Vector2D operator+(const Vector2D& v2) const 
    {
        return Vector2D(X + v2.X, Y + v2.Y);
    }
    inline void operator+=(const Vector2D& v2)
    {
        X = X + v2.X;
        Y = Y + v2.Y;
    }

    //difference
    inline Vector2D operator-(const Vector2D& v2) const 
    {
        return Vector2D(X - v2.X, Y - v2.Y);
    }

    // multiplication
    inline Vector2D operator*(const float scalar) const 
    {
        return Vector2D(X*scalar, Y*scalar);
    }

    // comparer distance
    static inline float Distance(Vector2D v1, Vector2D v2)
    {
        return sqrt((v2.X-v1.X)*(v2.X-v1.X)+(v2.Y-v1.Y)*(v2.Y-v1.Y));
    }

    // donner une direction
    static Vector2D MoveTowards(Vector2D initialPosition, Vector2D targetPosition, float move)
    {
        Vector2D v;
        if(initialPosition.X < targetPosition.X)
            if(targetPosition.X-initialPosition.X < move)
                v.X = targetPosition.X-initialPosition.X;
            else
                v.X = move;
        else if(initialPosition.X > targetPosition.X)
            if(targetPosition.X-initialPosition.X > -move)
                v.X = targetPosition.X-initialPosition.X;
            else
                v.X = -move;
        else
            v.X = 0;

        if(initialPosition.Y < targetPosition.Y)
            if(targetPosition.Y-initialPosition.Y < move)
                v.Y = targetPosition.Y-initialPosition.Y;
            else
                v.Y = move;
        else if(initialPosition.Y > targetPosition.Y)
            if(targetPosition.Y-initialPosition.Y > -move)
                v.Y = targetPosition.Y-initialPosition.Y;
            else
                v.Y = -move;
        else
            v.Y = 0;

        return v;
    }

    //affiche la valeur du vecteur
    void Log(std::string msg = "")
    {
        std::cout << msg << "(X Y) = (" << X << " " << Y << ")\n";
    }


};

#endif // VECTOR2D_H