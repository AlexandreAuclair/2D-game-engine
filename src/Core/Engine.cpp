#include "Engine.h"
#include "../Graphics/TextureManager.h"
#include "../Characters/Warrior.h"
#include "../Characters/Enemy.h"
#include "../Inputs/Input.h"
#include "../Timer/Timer.h"
#include "../Map/MapParser.h"
#include "../Camera/Camera.h"
#include "../Widget/Button.h"
#include "../Factory/ObjectFactory.h"
#include "../Widget/Menu.h"
#include "../Widget/Bar.h"
#include "../Characters/Spawner.h"
#include "../Object/Element.h"
#include "../Widget/Text.h"


Engine* Engine::s_Instance = nullptr; // des valeur random peuvent apparaitre et ne pas etre a nullptr so pour être sur

Menu* PauseMenu = nullptr;
Menu* OptionMenu = nullptr;
Menu* InventaireMenu = nullptr;
Warrior* player = nullptr;
Text* text = nullptr;
Text* text2 = nullptr;
Text* text3 = nullptr;
Text* text4 = nullptr;
Text* text5 = nullptr;
Text* text6 = nullptr;
std::string* inventaireText = nullptr;

bool Engine::Init()
{
    if(SDL_Init(SDL_INIT_VIDEO) != 0 && IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG) != 0)
    {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        return false;
    }

    if(TTF_Init() == -1)
    {
        std::cerr << "Failed to initialize TTF" << std::endl;
        return false;
    }

    /*
    * TODO : si le cette classe est le modele alors ceci est la vue et donc on doit encapsuler cela dans un classe
    */
    m_Window = SDL_CreateWindow("Gauntlet Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0); // le dernier c'est pour fullscreen mode
    if(m_Window == nullptr)
    {
        SDL_Log("Failed to create Window: %s", SDL_GetError());
        return false;
    }

    m_Renderer = SDL_CreateRenderer(m_Window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if(m_Renderer == nullptr)
    {
        SDL_Log("Failed to create Renderer: %s", SDL_GetError());
        return false;
    }
    /*
    *************** 
    */

       
    if(!MapParser::GetInstance()->Load())
    {
        std::cout << "Failed to load map\n";
    }

    m_LevelMap = MapParser::GetInstance()->GetMaps("level1");

    // Loader les images avec le texturemanager
    //TextureManager::GetInstance()->Load("miku", "assets/images.jpg");

    TextureManager::GetInstance()->ParseTextures("assets/textures.xml");

    //creer les propriete pour les characters
    Properties* props = new Properties("pRun_down", SCREEN_WIDTH/2, SCREEN_HEIGHT, 32, 32, 3, 3);
    Properties* props2 = new Properties("zRun_down", 100, 200, 32, 32, 3, 3);
    Properties* props3 = new Properties("menu1", 0, 0, 64, 64, 8, 8);
    Properties* props4 = new Properties("menu1", 512, 0, 64, 64, 4, 8);
    Properties* props5 = new Properties("potion", 400, SCREEN_HEIGHT/2, 16, 16, 3, 3);

    // creer les characters avec le ObjectFactory
    // Le player
    player = (Warrior*)ObjectFactory::GetInstance()->CreateObject("PLAYER", props);
    //le spanwer
    Spawner* zombieSpawner = (Spawner*)ObjectFactory::GetInstance()->CreateObject("SPAWNER", props2);
    zombieSpawner->SetChildrenProps(props2);

    Element* popo1 = (Element*)ObjectFactory::GetInstance()->CreateObject("ITEM", props5);
    props5->X += 75;
    Element* popo2 = (Element*)ObjectFactory::GetInstance()->CreateObject("ITEM", props5);
    props5->X += 75;
    Element* popo3 = (Element*)ObjectFactory::GetInstance()->CreateObject("ITEM", props5);
    popo1->SetName("potion");
    popo2->SetName("potion");
    popo3->SetName("potion");

    text = new Text("texte1", "assets/font/Consolas.ttf", 20, "espace pour tirer", {255, 255, 255, 255});
    text2 = new Text("texte2", "assets/font/Consolas.ttf", 20, "fleche pour bouger", {255, 255, 255, 255});
    text3 = new Text("texte3", "assets/font/Consolas.ttf", 20, "tuer les enemis", {255, 255, 255, 255});
    text4 = new Text("texte4", "assets/font/Consolas.ttf", 20, "et les nids", {255, 255, 255, 255});
    text5 = new Text("texte5", "assets/font/Consolas.ttf", 20, "trouver la sorti", {255, 255, 255, 255});
    //text6 = new Text("texte5", "assets/font/Terminal.ttf", 20, *inventaireText, {255, 255, 255, 255});

    //creer les menus
    PauseMenu = (Menu*)ObjectFactory::GetInstance()->CreateObject("MENU", props3);
    InventaireMenu = (Menu*)ObjectFactory::GetInstance()->CreateObject("MENU", props4);
    OptionMenu = (Menu*)ObjectFactory::GetInstance()->CreateObject("MENU", props4);
    PauseMenu->SetActive(false);
    InventaireMenu->SetActive(false);
    OptionMenu->SetActive(false);
    Button* ResumeButton = new Button(150, 140, 32, 32, 3, 3, PauseGame2, {"resume_n", "resume_h", "resume_p"});
    Button* QuitBoutton = new Button(150, 240, 32, 32, 3, 3, QuitButton, {"quit_n", "quit_h", "quit_p"});
    ResumeButton->SetActive(false);
    QuitBoutton->SetActive(false);
    PauseMenu->AddButton(ResumeButton);
    PauseMenu->AddButton(QuitBoutton);

    // L'enemi doit savoir ou est le player
    //zombie->SetTarget(player->GetTransform());

    // creer les boutton pour afficher le menu
    Button* menubtn = new Button(10, 10, 16, 16, 3, 3, OpenMenu, {"home_n", "home_h", "home_p"});
    Button* pausebtn = new Button(70, 10, 16, 16, 3, 3, PauseGame, {"pause_n", "pause_h", "pause_p"});
    Button* optbtn = new Button(130, 10, 16, 16, 3, 3, Options, {"option_n", "option_h", "option_p"});

    // garder en memoire les objets
    m_Scene.push_back(popo1);
    m_Scene.push_back(popo2);
    m_Scene.push_back(popo3);
    m_Scene.push_back(player);
    m_Scene.push_back(zombieSpawner);

    m_GUIScene.push_back(PauseMenu);
    m_GUIScene.push_back(ResumeButton);
    m_GUIScene.push_back(QuitBoutton);
    m_GUIScene.push_back(InventaireMenu);
    m_GUIScene.push_back(OptionMenu);
    m_GUIScene.push_back(menubtn);
    m_GUIScene.push_back(pausebtn);
    m_GUIScene.push_back(optbtn);
    m_GUIScene.push_back(player->GetHealthBar());

    // la camera suit le player
    Camera::GetInstance()->setTarget(player->GetOrigin());
    Camera::GetInstance()->setScale(3);

    return m_IsRunning = true;
}

bool Engine::Clean()
{
    for(auto object : m_Scene)
        object->Clean();
    
    for(auto object : m_GUIScene)
        object->Clean();
    //TextureManager::GetInstance()->Clean();// clean le texture manager
    SDL_DestroyRenderer(m_Renderer); // libere la memoire pour le renderer
    SDL_DestroyWindow(m_Window); // libere la memoire de la fenetre
    TTF_Quit(); // quitte SDL_ttf
    IMG_Quit(); // quitte SDL_image
    SDL_Quit(); // quitte SDL
}

void Engine::Quit()
{
    m_IsRunning = false;
}

void Engine::Update()
{
    float deltaTime = Timer::GetInstance()->GetDeltaTime();

    m_LevelMap->Update();
    if(!GetPause()){
        for(auto object : m_Scene)
        {
            if(object != nullptr)
                if(object->GetActive())
                    object->Update(deltaTime);
        }
            
    }

    if(player->IsInventaireDirty())
    {
        InventaireMenu->isDirty = true;
    }

    for(auto object : m_GUIScene)
        if(object->GetActive())
            object->Update(0);

    Camera::GetInstance()->Update(deltaTime);
}

void Engine::Render()
{
    // choisi la couleur du bg
    SDL_SetRenderDrawColor(m_Renderer, 124, 218, 254, 255);
    // fait en sorte que le renderer est toujours rafraichi
    SDL_RenderClear(m_Renderer);

    //TextureManager::GetInstance()->Draw("miku", 0, 0, 245, 205, 10);
    m_LevelMap->Render();


    for(auto object : m_Scene)
    {
        if(object->GetActive())
            object->Draw();
    }

    for(auto object : m_GUIScene)
    {
        if(object->GetActive())
            object->Draw();
    }

    if(OptionMenu->GetActive())
    {
        text->display(550, 80);
        text2->display(550, 130);
        text3->display(550, 180);
        text4->display(550, 230);
        text5->display(550, 280);
    }

    //afffiche le rendu
    SDL_RenderPresent(m_Renderer);
}

void Engine::Events()
{
    Input::GetInstance()->Listen();
}

void Engine::OpenMenu()
{
    if(InventaireMenu->GetActive())
    {
        InventaireMenu->SetActive(false);
    }
    else
    {
        InventaireMenu->AddList(player->GetInventaire());
        InventaireMenu->SetActive(true);
    }
    
    if(OptionMenu->GetActive())
    {
        OptionMenu->SetActive(false);
    }
}

void Engine::Options()
{
    if(OptionMenu->GetActive())
    {
        OptionMenu->SetActive(false);
    }
    else
    {
        OptionMenu->SetActive(true);
    }

    if(InventaireMenu->GetActive())
    {
        InventaireMenu->SetActive(false);
    }
}

void Engine::PauseGame()
{
    if(PauseMenu->GetActive())
    {
        PauseMenu->SetActive(false);
        for(auto button : PauseMenu->GetButtonList())
            button->SetActive(false);
        Engine::GetInstance()->SetPause(false);
    }
    else
    {
        PauseMenu->SetActive(true);
        for(auto button : PauseMenu->GetButtonList())
            button->SetActive(true);
        Engine::GetInstance()->SetPause(true);
    }

}

void Engine::PauseGame2()
{
    for(auto button : PauseMenu->GetButtonList())
            if(button->GetActive())
            {
                PauseMenu->SetActive(false);
                for(auto button : PauseMenu->GetButtonList())
                    button->SetActive(false);
                Engine::GetInstance()->SetPause(false);
            }

}

void Engine::QuitButton()
{
    for(auto button : PauseMenu->GetButtonList())
            if(button->GetActive())
            {
                Engine::GetInstance()->Quit();
            }
}