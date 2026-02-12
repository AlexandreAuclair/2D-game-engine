#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include <SDL2/SDL.h>

#include "IObject.h"
#include "../Physics/Transform.h"
#include "../Physics/Point.h"

// cette structure est la au cas ou on voudrait définir plusieur game object avec les même propriété on n'aura qu'a passé une struct Properties
struct Properties{

    Properties(std::string textureID, int x, int y, int width, int height, float sx=1, float sy=1, SDL_RendererFlip flip = SDL_FLIP_NONE)
    {
        X = x;
        Y = y;
        ScaleX = sx;
        ScaleY = sy;
        Flip = flip;
        Width = width;
        Height = height;
        TextureID = textureID;
    }

    std::string TextureID;
    int Width, Height;
    float X, Y, ScaleX, ScaleY;
    SDL_RendererFlip Flip;
};

// Chaque object dans l'engine sera composer de "game object" donc on implemente l'interface object
class GameObject : public IObject
{
public:
    GameObject(Properties* props) : m_TextureID(props->TextureID),
    m_Width(props->Width), m_Height(props->Height), m_Flip(props->Flip) 
    {
        m_Transform = new Transform(props->X, props->Y, props->ScaleX, props->ScaleY);

        float px = props->X + props->Width/2;
        float py = props->Y + props->Height/2;
        m_Origin = new Point(px, py);
        m_Activated = true;
    }

    GameObject(Transform* tf) 
    {
        m_Transform = tf;
    }

    inline Point* GetOrigin() { return m_Origin; }
    inline std::string GetTag() { return m_Tag; }
    inline Transform* GetTransform() { return m_Transform; }
    inline void SetActive(bool b) { m_Activated = b; }
    inline bool GetActive() { return m_Activated; }

    virtual void Draw() = 0;
    virtual void Update(float dt) = 0;
    virtual void Clean() = 0;

    virtual ~GameObject() = default;

protected:
    // Chaque object reçoit un transform qui sera sa position ansi que tout ce qui faut pour le dessiner a l'ecran
    Transform* m_Transform;
    int m_Width, m_Height;
    std::string m_TextureID;
    SDL_RendererFlip m_Flip;

    Point* m_Origin;
    std::string m_Tag;
    bool m_Activated;
};

#endif // GAMEOBJECT_H