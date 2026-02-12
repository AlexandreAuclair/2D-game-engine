#include "Enemy.h"
#include "../Graphics/TextureManager.h"
#include "../Inputs/Input.h"
#include "../Camera/Camera.h"
#include "../Core/Engine.h" 
#include "../Collision/CollisionHandler.h"
#include "../Factory/ObjectFactory.h"

static Enregistrer<Enemy> enregistrer("ENEMY");

Enemy::Enemy(Properties *props) : Character(props)
{
    m_Animator = new SpriteAnimator();
    m_Animator->SetProps(m_TextureID, 0, 1, 100);
    m_Rigidbody = new RigidBody();

    m_Collider = new BoxCollider();
    m_Collider->SetBuffer(0, 0, 0, 0);

    moveSpeed = 7;

    m_Tag = "Enemy";

    for(int i=0; i<Engine::GetInstance()->GetScene()->size(); i++)
    {
        if(Engine::GetInstance()->GetScene()->at(i)->GetTag() == "Player")
        {
            SetTarget(Engine::GetInstance()->GetScene()->at(i)->GetTransform());
        }
    }
}

void Enemy::Draw()
{
    m_Animator->Draw(m_Transform->position.X, m_Transform->position.Y, m_Width, m_Height, m_Transform->localScale.X, m_Transform->localScale.Y);

    //Debug box collider
    Vector2D cam = Camera::GetInstance()->GetPosition();
    SDL_Rect box = m_Collider->Get();
    box.x -= cam.X;
    box.y -= cam.Y;
    SDL_RenderDrawRect(Engine::GetInstance()->GetRenderer(), &box);
}

void Enemy::Clean()
{
    TextureManager::GetInstance()->Clean();
}

void Enemy::Update(float dt)
{

    if(m_Rigidbody->GetVelocity().X > moveSpeed && m_Rigidbody->GetVelocity().Y < -moveSpeed)
    {
        m_TextureID = "zRun_up_right";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
    }
    else if(m_Rigidbody->GetVelocity().X > moveSpeed && m_Rigidbody->GetVelocity().Y > moveSpeed)
    {
        m_TextureID = "zRun_down_right";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
    }
    else if(m_Rigidbody->GetVelocity().X < -moveSpeed && m_Rigidbody->GetVelocity().Y < -moveSpeed)
    {
        m_TextureID = "zRun_up_left";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
    }
    else if(m_Rigidbody->GetVelocity().X < -moveSpeed && m_Rigidbody->GetVelocity().Y > moveSpeed)
    {
        m_TextureID = "zRun_down_left";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
    }
    else if(m_Rigidbody->GetVelocity().X < -moveSpeed && (m_Rigidbody->GetVelocity().Y < moveSpeed && m_Rigidbody->GetVelocity().Y > -moveSpeed))
    {
        m_TextureID = "zRun_left";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
    }
    else if(m_Rigidbody->GetVelocity().X > moveSpeed && (m_Rigidbody->GetVelocity().Y < moveSpeed && m_Rigidbody->GetVelocity().Y > -moveSpeed))
    {
        m_TextureID = "zRun_right";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);

    }
    else if((m_Rigidbody->GetVelocity().X < moveSpeed && m_Rigidbody->GetVelocity().X > -moveSpeed) && m_Rigidbody->GetVelocity().Y < -moveSpeed)
    {
        m_TextureID = "zRun_up";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);

    }
    else if((m_Rigidbody->GetVelocity().X < moveSpeed && m_Rigidbody->GetVelocity().X > -moveSpeed) && m_Rigidbody->GetVelocity().Y > moveSpeed)
    {
        m_TextureID = "zRun_down";
        m_Animator->SetProps(m_TextureID, 0, 4, 100);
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
        

    m_Origin->X = m_Transform->position.X + m_Width/2;
    m_Origin->Y = m_Transform->position.Y + m_Height/2;

    float attackRadius = 64.0f;

    if(Vector2D::Distance(m_Target->position, m_Transform->position) > attackRadius){
        //std::cout << m_Target->position.X << " , " << m_Target->position.Y << " <- " << m_Transform->position.X << " , " << m_Transform->position.Y << std::endl;
        m_Rigidbody->ApplyForce(Vector2D::MoveTowards(m_Transform->position, m_Target->position, moveSpeed * dt));
    }
}

void Enemy::SetTarget(Transform *t)
{
    m_Target = t;
}
