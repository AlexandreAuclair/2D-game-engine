#ifndef WARRIOR_H
#define WARRIOR_H

#include <vector>
#include <map>
#include "Character.h"
#include "../Animation/SpriteAnimator.h"
#include "../Physics/RigidBody.h"
#include "../Physics/BoxCollider.h"
#include "../Object/Projectile.h"
#include "../Widget/Bar.h"
#include "../Object/Item.h"
#include "../Object/Element.h"

#define ATTACK_TIME 20.0f

class Warrior: public Character
{
public:
    Warrior(Properties* props);
    
    virtual void Draw() override;
    virtual void Clean() override;
    virtual void Update(float dt) override; 

    void NotifyHealthBar();
    bool CollisionWithEnemy(BoxCollider* b);
    bool CollisionWithItem(BoxCollider* b);

    inline float GetHeatlh(){ return m_Health; }
    inline void SetHealth(float f){ m_Health = f; if(m_Health > m_MaxHealth){m_Health = m_MaxHealth;} }
    inline float GetMaxHealth(){ return m_MaxHealth; }
    inline void SetMaxHealth(float f){m_MaxHealth = f;}
    inline Bar* GetHealthBar(){ return m_HealthBar; }
    inline std::vector<Item*> GetInventaire(){ return m_Inventaire; }
    bool IsInventaireDirty(){ return m_Dirty; }

private:
    void AnimationState();


    bool m_IsAttacking;
    bool m_IsWalking;

    SpriteAnimator* m_Animator;
    RigidBody* m_Rigidbody;
    BoxCollider* m_Collider;
    std::string m_AttackTextureID;

    Vector2D m_LastSafePosition;

    float m_MoveSpeed;
    float m_AttackTime;
    Vector2D m_Direction;
    float m_Health;
    float m_MaxHealth;

    std::vector<Projectile*> m_Projectiles;
    std::vector<Item*> m_Inventaire;
    bool m_Dirty;

    Bar* m_HealthBar;

};

#endif // WARRIOR_H