#ifndef CHARACTER_H
#define CHARACTER_H

#include "../Object/GameObject.h"
#include <string>

// Ceci est une classe abstract qui définira les character
class Character : public GameObject 
{
public:
    Character(Properties* props) : GameObject(props) {}

    virtual void Draw()=0;
    virtual void Clean()=0;
    virtual void Update(float dt)=0; 

protected:
    std::string m_Name;
};

#endif // CHARACTER_H