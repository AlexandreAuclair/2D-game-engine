#include "Element.h"

static Enregistrer<Element> enregistrer("ITEM");

Element::Element(Properties* props) : GameObject(props)
{
    m_Tag = "Item";
    m_Collider = new BoxCollider();
    m_Collider->SetBuffer(0, 0, 0, 0);
    m_Activated = true;
}

void Element::Draw()
{
    TextureManager::GetInstance()->Draw(m_TextureID, m_Transform->position.X, m_Transform->position.Y, 
        m_Width, m_Height, m_Transform->localScale.X, m_Transform->localScale.Y);

    //Debug box collider
    Vector2D cam = Camera::GetInstance()->GetPosition();
    SDL_Rect box = m_Collider->Get();
    box.x -= cam.X;
    box.y -= cam.Y;
    SDL_RenderDrawRect(Engine::GetInstance()->GetRenderer(), &box);
}

void Element::Update(float dt)
{
    m_Collider->Set(m_Transform->position.X, m_Transform->position.Y, m_Width*m_Transform->localScale.X, m_Height*m_Transform->localScale.Y);
}

void Element::Clean()
{

}