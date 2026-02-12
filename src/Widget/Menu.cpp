#include "Menu.h"
#include "../Graphics/TextureManager.h"
#include "../Factory/ObjectFactory.h"
#include "../Camera/Camera.h"

static Enregistrer<Menu> enregistrer("MENU");

void Menu::Draw()
{
    Vector2D cam = Camera::GetInstance()->GetPosition();
    TextureManager::GetInstance()->DrawFrame(m_TextureID, m_Transform->position.X+cam.X, m_Transform->position.Y+cam.Y, 
        m_Width, m_Height, 0, 1, m_Transform->localScale.X, m_Transform->localScale.Y);

    m_TextePos = 0;
    for(int i=0; i<m_Texts.size(); i++)
    {
        if(m_Texts.at(i) != nullptr)
            m_Texts.at(i)->display(550, 80+m_TextePos);
        m_TextePos += 50;
    }
}

void Menu::Update(float dt)
{
    if(isDirty){
        for(int i=0; i<m_Items.size(); i++)
            TextureManager::GetInstance()->Drop("text"+std::to_string(i));
        m_Texts.clear();
        m_Texts.shrink_to_fit();
        

        for(int i=0; i<m_Items.size(); i++)
        {
            Text* t = new Text("text"+std::to_string(i), "assets/font/Terminal.ttf", 20, m_Items.at(i)->Nom+" x "+std::to_string(m_Items.at(i)->NbElement), {255, 255, 255, 255});
            AddText(t);
        }
        isDirty = false;
    }
}

void Menu::Clean()
{
    m_Buttons.clear();
    m_Buttons.shrink_to_fit();
    TextureManager::GetInstance()->Clean();
}

void Menu::AddButton(Button* but)
{
    m_Buttons.push_back(but);
}

void Menu::AddList(std::vector<Item*> inventaire)
{
    m_Items = inventaire;
}

void Menu::AddText(Text* t)
{
    m_Texts.push_back(t);
}