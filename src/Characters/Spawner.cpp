#include "Spawner.h"
#include"../Graphics/TextureManager.h"
#include "../Factory/ObjectFactory.h"
#include "../Core/Engine.h"

static Enregistrer<Spawner> enregistrer("SPAWNER");

Spawner::Spawner(Properties* props) : GameObject(props)
{
    m_SpawnTime = 0;
    m_Tag = "Spawner";
}

void Spawner::Draw()
{
    TextureManager::GetInstance()->DrawFrame(m_TextureID, m_Transform->position.X, m_Transform->position.Y, 
        m_Width, m_Height, 0, 1, m_Transform->localScale.X, m_Transform->localScale.Y);
}

void Spawner::Clean()
{
    m_EnemyList.clear();
    m_EnemyList.shrink_to_fit();
    TextureManager::GetInstance()->Clean();
}

void Spawner::Update(float dt)
{
    if(m_EnemyList.size() < 3 && m_SpawnTime == 0)
    {
        m_SpawnTime = SPAWN_TIME;
        Enemy* zombie = (Enemy*)ObjectFactory::GetInstance()->CreateObject("ENEMY", m_EnemyProps);
        m_EnemyList.push_back(zombie);
        Engine::GetInstance()->GetScene()->push_back(zombie);
    }
    else
    {
        if(m_SpawnTime > 0)
            m_SpawnTime -= 0.1f;
        else if(m_SpawnTime <= 0)
            m_SpawnTime = 0;
    }
}
