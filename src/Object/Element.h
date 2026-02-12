#ifndef ELEMENT_H
#define ELEMENT_H

#include <string>

#include "GameObject.h"
#include "../Graphics/TextureManager.h"
#include "../Factory/ObjectFactory.h"
#include "../Physics/BoxCollider.h"
#include "../Camera/Camera.h"
#include "../Core/Engine.h"

class Element : public GameObject
{
public:
    Element(Properties* props);

    virtual void Draw();
    virtual void Update(float dt);
    virtual void Clean();

    inline void SetName(std::string s){ m_Name = s; }
    inline std::string GetName(){ return m_Name; }
    inline BoxCollider* GetCollider(){ return m_Collider; }

private:
    std::string m_Name;
    BoxCollider* m_Collider;
};

#endif //ELEMENT_H