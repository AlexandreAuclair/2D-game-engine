#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
#include "../Animation/SpriteAnimator.h"
#include "../Physics/RigidBody.h"
#include "../Physics/BoxCollider.h"

class Enemy : public Character
{
public:
    Enemy(Properties* props);
    
    virtual void Draw();
    virtual void Clean();
    virtual void Update(float dt); 

    inline BoxCollider* GetCollider(){ return m_Collider; }

    void SetTarget(Transform* t);

private:
    SpriteAnimator* m_Animator;
    RigidBody* m_Rigidbody;
    BoxCollider* m_Collider;

    Vector2D m_LastSafePosition;
    Transform* m_Target;

    float moveSpeed;

};

#endif // ENEMY_H