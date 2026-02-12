#ifndef SPAWNER_H
#define SPAWNER_H

#include "../Object/GameObject.h"
#include "Enemy.h"
#include <vector>

#define SPAWN_TIME 20.0f

class Spawner : public GameObject
{
public:
    Spawner(Properties* props);

    virtual void Draw();
    virtual void Clean();
    virtual void Update(float dt); 

    inline void SetChildrenTarget(Transform* t) { for(auto enemy : m_EnemyList) enemy->SetTarget(t);}
    inline void SetChildrenProps(Properties* p) { m_EnemyProps = p; }

    std::vector<Enemy*>* GetList(){return &m_EnemyList;}

private:
    std::vector<Enemy*> m_EnemyList;
    float m_SpawnTime;
    Properties* m_EnemyProps;
};

#endif //SPAWNER_H