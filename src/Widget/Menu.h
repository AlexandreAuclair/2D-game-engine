#ifndef MENU_H
#define MENU_H

#include "../Object/GameObject.h"
#include "../Object/Item.h"
#include "Text.h"
#include <vector>
#include "Button.h"

class Menu : public GameObject
{
public:
    Menu(Properties* props) : GameObject(props) {}

    virtual void Draw();
    virtual void Update(float dt);
    virtual void Clean();

    void AddButton(Button* but);
    void AddList(std::vector<Item*> list);
    void AddText(Text* textes);

    inline std::vector<Button*> GetButtonList() { return m_Buttons; }

    bool isDirty;
private:
    int m_SelectedIndex;
    std::vector<Button*> m_Buttons;
    std::vector<Item*> m_Items;
    std::vector<Text*> m_Texts;

    int m_TextePos;
    
};

#endif //MENU_H