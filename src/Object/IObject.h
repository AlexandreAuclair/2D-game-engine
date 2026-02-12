#ifndef IOBJECT_H
#define IOBJECT_H

// Ceci est l'interface object tout objet de l'engine doit implementer ces trois methodes
class IObject
{
public:
    virtual void Draw() = 0;
    virtual void Update(float dt) = 0;
    virtual void Clean() = 0;
};

#endif // IOBJECT_H