#ifndef ENGINE_H
#define ENGINE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "../Map/GameMap.h"
#include <fstream>

#ifndef SCREEN_WIDTH 
#define SCREEN_WIDTH 800
#endif
#ifndef SCREEN_HEIGHT
#define SCREEN_HEIGHT 592
#endif

class GameObject;

class Engine {

public:
    
    static Engine* GetInstance(){
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new Engine(); 
    }

    bool Init();
    bool Clean();
    void Quit();

    void Update();
    void Render();
    void Events();

    // inline pour optimiser parce que c'est des fonctions simple
    inline bool IsRunning(){ return m_IsRunning; } // on veut savoir si l'engine est toujours en fonction.
    inline SDL_Renderer* GetRenderer(){ return m_Renderer; }
    inline SDL_Window* GetWindow(){ return m_Window; }

    inline GameMap* GetMap() { return m_LevelMap; }
    inline std::vector<GameObject*>* GetScene() { return &m_Scene; }
    inline bool GetPause() { return m_Paused; }
    inline void SetPause(bool b) { m_Paused = b;}

private:
    Engine(){} // le constructor doit être privee pour ne pas qu'on construise plus qu'un engine.

    static void OpenMenu();
    static void Options();
    static void PauseGame();
    static void PauseGame2();

    static void QuitButton();

    bool m_IsRunning;
    static Engine* s_Instance; // on veut pas que la class soit instaciable plus d'une fois.

    GameMap* m_LevelMap;
    SDL_Window* m_Window;
    SDL_Renderer* m_Renderer;
    std::vector<GameObject*> m_Scene;
    std::vector<GameObject*> m_GUIScene;
    std::ofstream monFlux;
    
    bool m_Paused = false;
};

#endif// ENGINE_H