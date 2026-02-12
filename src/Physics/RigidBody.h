#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "Vector2D.h"

#define UNI_MASS 1.0f
#define GRAVITY 9.8f

#define FORWARD 1
#define BACKWARD -1

#define UPWARD -1
#define DOWNWARD 1

class RigidBody
{
public:
    RigidBody() {
        m_Mass = UNI_MASS;
        m_Gravity = GRAVITY;
        m_UseGravity = false;
    }

    //setter de la mass et la gravite
    inline void SetMass(float mass){m_Mass = mass;}
    inline void setGravity(float gravity){m_Gravity = gravity;}

    // Force 
    inline void ApplyForce(Vector2D F){m_Force = F;}
    inline void UnsetForce(){m_Force = Vector2D(0,0);}

    // Friction
    inline void ApplyFriction(Vector2D Fr){m_Friction = Fr;}
    inline void UnsetFriction(){m_Friction = Vector2D(0,0);}

    //Getters
    inline float GetMass(){return m_Mass;}
    inline Vector2D GetPosition(){return m_Position;}
    inline Vector2D GetVelocity(){return m_Velocity;}
    inline Vector2D GetAcceleration(){return m_Accelaration;}

    // update methode
    void Update(float dt)
    {
        // si l'utilisateur veut faire un jeux platformeur activer la gravite
        if(!m_UseGravity) m_Gravity = 0;
        m_Accelaration.X = (m_Force.X + m_Friction.X)/m_Mass; // regle de mouvement sur les object qui tombe : a=(w-D)/m
         // Quand la force de mouvement egale au poid alors l'acceleration =0
        m_Accelaration.Y = m_Gravity + m_Force.Y/m_Mass; // puis : W = D = Cd*((rV^2)/2)*A
        // la velocity egale a acceleration x delta temps -> on integre
        m_Velocity = m_Accelaration*dt;
        // on integre encore pour avoir la positon
        m_Position = m_Velocity*dt;
    }


private:
    bool m_UseGravity;
    float m_Mass;
    float m_Gravity;

    Vector2D m_Force;
    Vector2D m_Friction;

    Vector2D m_Position;
    Vector2D m_Velocity;
    Vector2D m_Accelaration;
};

#endif