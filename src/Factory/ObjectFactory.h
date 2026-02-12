#ifndef OBJECTFACTORY_H
#define OBJECTFACTORY_H

#include <map>
#include <string>
#include <memory>
#include "../Object/GameObject.h"

class ObjectFactory
{
public:
    static ObjectFactory* GetInstance(){
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new ObjectFactory(); 
    }

    GameObject* CreateObject(std::string type, Properties* props);
    void RegisterType(std::string className, std::function<GameObject*(Properties* props)> type);

private:
    ObjectFactory(){}
    static ObjectFactory* s_Instance;
    std::map<std::string, std::function<GameObject*(Properties* props)>> m_TypeRegistry;
};

template<typename Type>
class Enregistrer
{
public:
    Enregistrer(std::string className)
    {
        ObjectFactory::GetInstance()->RegisterType(className, [](Properties* props)->GameObject* {return new Type(props);});
    }
};

#endif // OBJECTFACTORY_H