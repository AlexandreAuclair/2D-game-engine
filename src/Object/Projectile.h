#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "GameObject.h"
#include "../Graphics/TextureManager.h"
#include "../Physics/BoxCollider.h"
#include "../Collision/CollisionHandler.h"
#include "../Camera/Camera.h"  

class Projectile : public GameObject
{
public:
    Projectile(Properties* props) : GameObject(props)
    {
        m_MoveSpeed = 9;
        m_Collider = new BoxCollider();
        m_Collider->Set(m_Transform->position.X, m_Transform->position.Y, m_Width*m_Transform->localScale.X, m_Height*m_Transform->localScale.Y);
        m_Collider->SetBuffer(-20, -20, 32, 32);
        m_Tag = "Sword";
        m_Animator = new SpriteAnimator();
        m_Animator->SetProps(m_TextureID, 0, 8, 100);
    }

    virtual void Draw()
    {
        m_Animator->Draw(m_Transform->position.X, m_Transform->position.Y, m_Width, m_Height, m_Transform->localScale.X, m_Transform->localScale.Y);
        
        //Debug box collider
        Vector2D cam = Camera::GetInstance()->GetPosition();
        SDL_Rect box = m_Collider->Get();
        box.x -= cam.X;
        box.y -= cam.Y;
        SDL_RenderDrawRect(Engine::GetInstance()->GetRenderer(), &box);
    }

    virtual void Update(float dt)
    {
        m_Animator->Update(dt);
        m_Transform->position += m_Direction * m_MoveSpeed;
        m_Collider->Set(m_Transform->position.X, m_Transform->position.Y, m_Width*m_Transform->localScale.X, m_Height*m_Transform->localScale.Y);
        
    }

    virtual void Clean()
    {
        delete this;
    }

    inline void SetDirection(Vector2D v){ m_Direction = v; }
    inline Vector2D GetDirection(){ return m_Direction; }

    inline BoxCollider* GetCollider(){ return m_Collider; }

private:
    Vector2D m_Direction;
    float m_MoveSpeed;

    BoxCollider* m_Collider;
    SpriteAnimator* m_Animator;
};

#endif //PROJECTILE_H