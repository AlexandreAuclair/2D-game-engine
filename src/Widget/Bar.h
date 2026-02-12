#ifndef BAR_H
#define BAR_H
#include "Button.h"
#include "../Graphics/TextureManager.h"
#include "../Camera/Camera.h"
#include "../Inputs/Input.h"

class Bar : public GameObject
{
public:
    Bar(Properties* props, float point, float maxPoint) : GameObject(props) 
    {
        m_Points = point;
        m_MaxPoints = maxPoint;
        m_TakingDamage = false;
        m_OriginalWidth = m_Width;
    }

    virtual void Draw()
    {
        Vector2D cam = Camera::GetInstance()->GetPosition();
        TextureManager::GetInstance()->DrawRect(m_Transform->position.X+cam.X, m_Transform->position.Y+cam.Y, m_Width, m_Height, m_Transform->localScale.X, m_Transform->localScale.Y,
        255,0,0,255);
    }

    virtual void Update(float dt)
    {
        m_Width = (int)((m_Points/m_MaxPoints)* m_OriginalWidth);
        
        //debug vie
        /*
        if(Input::GetInstance()->GetKeyDown(SDL_SCANCODE_0) && !m_TakingDamage)
        {
            m_TakingDamage = true;
            m_Points -= 1;
        }

        if(!Input::GetInstance()->GetKeyDown(SDL_SCANCODE_0) && m_TakingDamage)
        {
            m_TakingDamage = false;
        }
        */
    }

    virtual void Clean()
    {

    }

    void mise_a_jour(float f1, float f2)
    {
        m_Points = f1;
        m_MaxPoints = f2;
    }


private:
    float m_Points;
    float m_MaxPoints;
    bool m_TakingDamage;
    float m_OriginalWidth;

};

#endif // BAR_H