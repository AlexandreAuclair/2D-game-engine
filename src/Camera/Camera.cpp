#include "Camera.h"

Camera* Camera::s_Instance = nullptr;

void Camera::Update(float dt)
{
    if(m_Target != nullptr)
    {
        //centrer la camera
        m_ViewBox.x = m_Target->X - SCREEN_WIDTH / 2;
        m_ViewBox.y = m_Target->Y - SCREEN_HEIGHT / 2;

        // on doit empecher d'avoir la cam moins que les bounderies
        if(m_ViewBox.x < 0)
        {
            m_ViewBox.x = 0;
        }

        if(m_ViewBox.y < 0)
        {
            m_ViewBox.y = 0;
        }

        if(m_ViewBox.x > (scale*SCREEN_WIDTH - m_ViewBox.w))
        {
            m_ViewBox.x = (scale*SCREEN_WIDTH - m_ViewBox.w);
        }

        if(m_ViewBox.y > (scale*SCREEN_HEIGHT - m_ViewBox.h))
        {
            m_ViewBox.y = (scale*SCREEN_HEIGHT - m_ViewBox.h);
        }

        m_Position = Vector2D(m_ViewBox.x, m_ViewBox.y);
    }
}
