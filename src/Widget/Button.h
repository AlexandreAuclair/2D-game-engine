#ifndef BUTTON_H
#define BUTTON_H

#include <SDL2/SDL.h>
#include <string>
#include <vector>
#include "../Inputs/Input.h"
#include "../Object/GameObject.h"
#include "../Graphics/TextureManager.h"
#include "../Camera/Camera.h"

using TextureIdList = std::vector<std::string>;

enum ButtonState {NORMAL=0, HOVER=1, PRESSED=2};

class Button : public GameObject {
public:
    // Le callback est que tu veux qqch qui ce passe quand on clic dessus
    Button(int x, int y, int width, int height, float scaleX, float scaleY, void (*callback)(), TextureIdList textureIDs) : GameObject(new Transform())
    {
        m_Transform->position.X = x;
        m_Transform->position.Y = y;
        m_Transform->localScale.X = scaleX;
        m_Transform->localScale.Y = scaleY;
        m_Width = width;
        m_Height = height;
        m_Callback = callback;
        m_TextureIDs = textureIDs;
        m_TextureID = textureIDs[NORMAL];
        TextureManager::GetInstance()->QueryTexture(m_TextureID, &m_Width, &m_Height);
        // on veut garder un espace pour que quand on entre avec la souris on update l'etat
        m_Shape = {(int)m_Transform->position.X, (int)m_Transform->position.Y, (int)(m_Width*scaleX), (int)(m_Height*scaleY)};
        m_Tag = "Button";
    }

    ~Button()
    {
        m_TextureIDs.clear();
        m_TextureIDs.shrink_to_fit();
    }

    virtual void Clean() override
    {
        for(auto id : m_TextureIDs)
            TextureManager::GetInstance()->Drop(id);
        m_TextureIDs.clear();
        m_TextureIDs.shrink_to_fit();
    }

    virtual void Update(float dt) override
    {
        Vector2D pos = Input::GetInstance()->GetMousePosition();
        SDL_Point point = {(int)pos.X, (int)pos.Y};

        if(SDL_PointInRect(&point, &m_Shape))
        {
            if(Input::GetInstance()->GetMouseButtonDown(LEFT) && m_IsReleased)
            {
                m_Callback();
                m_IsReleased = false;
                m_TextureID = m_TextureIDs[PRESSED];
            }
            else if(!Input::GetInstance()->GetMouseButtonDown(LEFT))
            {
                m_IsReleased = true;
                m_TextureID = m_TextureIDs[HOVER];
            }
        }
        else
        {
            m_TextureID = m_TextureIDs[NORMAL];
        }
    }

    virtual void Draw() override
    {
        Vector2D cam = Camera::GetInstance()->GetPosition();
        TextureManager::GetInstance()->Draw(m_TextureID, m_Transform->position.X+cam.X, m_Transform->position.Y+cam.Y, m_Width, m_Height, m_Transform->localScale.X, m_Transform->localScale.Y);
    }

private:
    SDL_Rect m_Shape;
    // est-ce que le btn de la souris est appuyer?
    bool m_IsReleased;
    void (*m_Callback) ();
    TextureIdList m_TextureIDs;
};

#endif //BUTTON_H