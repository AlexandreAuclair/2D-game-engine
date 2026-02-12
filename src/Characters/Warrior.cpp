#include "Warrior.h"
#include "../Graphics/TextureManager.h"
#include "../Inputs/Input.h"
#include "../Camera/Camera.h"
#include "../Core/Engine.h" 
#include "../Collision/CollisionHandler.h"
#include "Spawner.h"
#include "../Factory/ObjectFactory.h"

static Enregistrer<Warrior> enregistrer("PLAYER");

Warrior::Warrior(Properties *props) : Character(props)
{
    m_Animator = new SpriteAnimator();
    m_Animator->SetProps(m_TextureID, 0, 1, 100);
    m_Rigidbody = new RigidBody();

    m_Collider = new BoxCollider();
    m_Collider->SetBuffer(-20, -20, 32, 32);

    m_MoveSpeed = 9;
    m_AttackTime = ATTACK_TIME;
    m_IsAttacking = false;
    m_Health = 100;
    m_MaxHealth = 100;

    m_Tag = "Player";
    m_AttackTextureID = "pSlash_down";
    m_Direction = Vector2D(0,1);
    m_HealthBar = new Bar(new Properties("healthBar", 100, SCREEN_HEIGHT - 50, 32, 10, 3,3), m_Health, m_MaxHealth);
}

void Warrior::Draw()
{
    for(auto projectile : m_Projectiles)
        projectile->Draw();

    m_Animator->Draw(m_Transform->position.X, m_Transform->position.Y, m_Width, m_Height, m_Transform->localScale.X, m_Transform->localScale.Y);

    //Debug box collider
    Vector2D cam = Camera::GetInstance()->GetPosition();
    SDL_Rect box = m_Collider->Get();
    box.x -= cam.X;
    box.y -= cam.Y;
    SDL_RenderDrawRect(Engine::GetInstance()->GetRenderer(), &box);
}

void Warrior::Update(float dt)
{
    m_Dirty = false;
    for(auto projectile : m_Projectiles)
    {
        projectile->Update(dt);
        if(CollisionWithEnemy(projectile->GetCollider()))
        {
            projectile->Clean();
            m_Projectiles.erase(m_Projectiles.begin());
        }
    }

    // courir vers le nord-est
    if(Input::GetInstance()->GetAxisKey(HORIZONTAL) == FORWARD && Input::GetInstance()->GetAxisKey(VERTICAL) == UPWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_up_right";
        m_AttackTextureID = "pSlash_up";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(FORWARD*m_MoveSpeed,UPWARD*m_MoveSpeed));
        m_IsWalking = true;
        m_Direction = Vector2D(1,-1);
    }
    //courir vers le sud-est
    else if(Input::GetInstance()->GetAxisKey(HORIZONTAL) == FORWARD && Input::GetInstance()->GetAxisKey(VERTICAL) == DOWNWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_down_right";
        m_AttackTextureID = "pSlash_down";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(FORWARD*m_MoveSpeed,DOWNWARD*m_MoveSpeed));
        m_IsWalking = true;
        m_Direction = Vector2D(1,1);
    }
    //courir vers le nord-ouest
    else if(Input::GetInstance()->GetAxisKey(HORIZONTAL) == BACKWARD && Input::GetInstance()->GetAxisKey(VERTICAL) == UPWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_up_left";
        m_AttackTextureID = "pSlash_up";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(BACKWARD*m_MoveSpeed,UPWARD*m_MoveSpeed));
        m_IsWalking = true;
        m_Direction = Vector2D(-1,-1);
    }
    //courir vers le sud-ouest
    else if(Input::GetInstance()->GetAxisKey(HORIZONTAL) == BACKWARD && Input::GetInstance()->GetAxisKey(VERTICAL) == DOWNWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_down_left";
        m_AttackTextureID = "pSlash_down";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(BACKWARD*m_MoveSpeed,DOWNWARD*m_MoveSpeed));
        m_IsWalking = true;
        m_Direction = Vector2D(-1,1);
    }
    //courir vers l'ouest
    else if(Input::GetInstance()->GetAxisKey(HORIZONTAL) == BACKWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_left";
        m_AttackTextureID = "pSlash_left";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(BACKWARD*m_MoveSpeed,0));
        m_IsWalking = true;
        m_Direction = Vector2D(-1,0);
    }
    //courir vers l'est
    else if(Input::GetInstance()->GetAxisKey(HORIZONTAL) == FORWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_right";
        m_AttackTextureID = "pSlash_right";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(FORWARD*m_MoveSpeed,0));
        m_IsWalking = true;
        m_Direction = Vector2D(1,0);
    }
    //courir vers le nord
    else if(Input::GetInstance()->GetAxisKey(VERTICAL) == UPWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_up";
        m_AttackTextureID = "pSlash_up";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(0,UPWARD*m_MoveSpeed));
        m_IsWalking = true;
        m_Direction = Vector2D(0,-1);
    }
    //courir vers le sud
    else if(Input::GetInstance()->GetAxisKey(VERTICAL) == DOWNWARD && !m_IsAttacking)
    {
        m_TextureID = "pRun_down";
        m_AttackTextureID = "pSlash_down";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
        m_Rigidbody->ApplyForce(Vector2D(0,DOWNWARD*m_MoveSpeed));
        m_IsWalking = true;
        m_Direction = Vector2D(0,1);
    }
    //pas courir
    else
    {
        m_Animator->SetProps(m_TextureID, 0, 1, 100);
        m_Rigidbody->UnsetForce();
        m_IsWalking = false;
    }

    if(Input::GetInstance()->GetKeyDown(SDL_SCANCODE_SPACE))
    {
        m_Rigidbody->UnsetForce();
        m_IsAttacking = true;
    }

    //attack timer
    if(m_IsAttacking && m_AttackTime > 0)
    {
        m_AttackTime -= dt;
    }
    else
    {
        m_IsAttacking = false;
        m_AttackTime = ATTACK_TIME;
    }

    if(m_IsAttacking)
    {
        m_Animator->SetProps(m_AttackTextureID, 0, 4, 100);
        if(m_Projectiles.size() < 1)
        {
            Properties* props = new Properties("sword", m_Transform->position.X, m_Transform->position.Y, 32, 32, 3, 3);
            Projectile* p = new Projectile(props);
            p->SetDirection(m_Direction);
            p->SetActive(true);
            m_Projectiles.push_back(p);
        }
    }

    m_Rigidbody->Update(dt);

    m_LastSafePosition.X = m_Transform->position.X;
    m_LastSafePosition.Y = m_Transform->position.Y;
    m_Transform->Translate(m_Rigidbody->GetPosition());
    Vector2D cam = Camera::GetInstance()->GetPosition();

    m_Animator->Update(dt);

    m_Collider->Set(m_Transform->position.X, m_Transform->position.Y, m_Width*m_Transform->localScale.X, m_Height*m_Transform->localScale.Y);

    if(CollisionHandler::GetInstance()->MapCollision(m_Collider->Get()))
    {
        m_Transform->position.X = m_LastSafePosition.X;
        m_Transform->position.Y = m_LastSafePosition.Y;
    }

    if(CollisionWithEnemy(m_Collider))
    {
        m_Health -= 7;
        NotifyHealthBar();
    }

    if(CollisionWithItem(m_Collider))
    {
        for(int i=0; i<m_Inventaire.size(); i++)
        {
            std::cout << m_Inventaire.at(i)->Nom << ", " << m_Inventaire.at(i)->NbElement << std::endl;
        }
    }
    

    for(int i=0; i<m_Projectiles.size(); i++)
    {
        if(CollisionHandler::GetInstance()->MapCollision(m_Projectiles.at(i)->GetCollider()->Get()))
        {
            m_Projectiles.at(i)->Clean();
            m_Projectiles.erase(m_Projectiles.begin()+i);
        }
    }


    m_Origin->X = m_Transform->position.X + m_Width / 2;
    m_Origin->Y = m_Transform->position.Y + m_Height/2;
}

void Warrior::Clean()
{
    for(auto projectile : m_Projectiles)
        projectile->Clean();

    TextureManager::GetInstance()->Clean();
}

void Warrior::NotifyHealthBar()
{
    m_HealthBar->mise_a_jour(m_Health, m_MaxHealth);
}

bool Warrior::CollisionWithEnemy(BoxCollider * b)
{
    for(int i=0; i<Engine::GetInstance()->GetScene()->size(); i++)
    {
        Spawner* s; 
        if(Engine::GetInstance()->GetScene()->at(i)->GetTag() == "Spawner")
        {
            s = (Spawner*)Engine::GetInstance()->GetScene()->at(i);
        }

        if(Engine::GetInstance()->GetScene()->at(i)->GetTag() == "Enemy")
        {
            Enemy* e = (Enemy*)Engine::GetInstance()->GetScene()->at(i);
            BoxCollider* box = e->GetCollider();
            
            if(CollisionHandler::GetInstance()->CheckCollision(b->Get(), box->Get()))
            {
                // collision avec l'enemie
                Engine::GetInstance()->GetScene()->erase(Engine::GetInstance()->GetScene()->begin()+i);
                for(int j=0; j<s->GetList()->size(); j++)
                {
                    if(s->GetList()->at(j) == e)
                        s->GetList()->erase(s->GetList()->begin()+j);
                }
                return true;
            }
        }
    }
    return false;
}

bool Warrior::CollisionWithItem(BoxCollider * b)
{
    for(int i=0; i<Engine::GetInstance()->GetScene()->size(); i++)
    {
        if(Engine::GetInstance()->GetScene()->at(i)->GetTag() == "Item")
        {
            Element* e = (Element*)Engine::GetInstance()->GetScene()->at(i);
            BoxCollider* box = e->GetCollider();
            
            if(CollisionHandler::GetInstance()->CheckCollision(b->Get(), box->Get()))
            {
                // collision avec l'item
                if(m_Inventaire.size() > 0)
                {
                    for(int i=0; i<m_Inventaire.size(); i++)
                    {
                        if(m_Inventaire.at(i)->Nom == e->GetName())
                        {
                            m_Inventaire.at(i)->NbElement++;
                            m_Dirty = true;
                        }
                        else
                        {
                            m_Inventaire.push_back(new Item(e->GetName(), 1));
                            m_Dirty = true;
                        }
                    }
                }
                else
                {
                    m_Inventaire.push_back(new Item(e->GetName(), 1));
                    m_Dirty = true;
                }
                
                
                Engine::GetInstance()->GetScene()->erase(Engine::GetInstance()->GetScene()->begin()+i);
                return true;
            }
        }
    }
    return false;
}