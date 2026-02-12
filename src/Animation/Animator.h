#ifndef ANIMATOR_H
#define ANIMATOR_H

#include <string>
#include <SDL2/SDL.h>

// une class abstract qui demande d'implementer certaine chose de l'animation
class Animator
{

public:
    Animator(bool repeat = true) : m_Repeat(repeat) { m_IsEnded = false; }

    virtual void Update(float dt) = 0;
    inline bool IsEnded(){ return m_IsEnded; }

protected:
    bool m_Repeat, m_IsEnded;
    int m_CurrentFrame;
};

#endif