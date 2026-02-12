#include "Input.h"
#include "../Core/Engine.h"

Input* Input::s_Instance = nullptr;

Input::Input()
{
    m_KeyStates = SDL_GetKeyboardState(nullptr);
}

void Input::Listen()
{
    SDL_Event event;

    while(SDL_PollEvent(&event))
    {
        switch(event.type)
        {
            case SDL_QUIT: 
                Engine::GetInstance()->Quit();
                break;
            case SDL_KEYDOWN:
                KeyUpdate();
                break;
            case SDL_KEYUP: 
                KeyUpdate();
                break;
            case SDL_MOUSEMOTION:
                MouseMove();
                break;
            case SDL_MOUSEBUTTONDOWN:
                MouseMove();
                break;
            case SDL_MOUSEBUTTONUP:
                MouseMove();
                break;
        }
    }
}

void Input::KeyUpdate()
{
    m_KeyStates = SDL_GetKeyboardState(nullptr);

}

void Input::MouseMove()
{
    int x,y;
    m_MouseStates = SDL_GetMouseState(&x,&y);
    m_MousePos.X = x;
    m_MousePos.Y = y;
}

int Input::GetAxisKey(Axis axis)
{
    //retourne 1 ou -1 selon la direction des touche appuyer ou 0 si rien est appuyer
    switch (axis)
    {
    case HORIZONTAL:
        if(GetKeyDown(SDL_SCANCODE_D) || GetKeyDown(SDL_SCANCODE_RIGHT))
            return 1;
        if(GetKeyDown(SDL_SCANCODE_A) || GetKeyDown(SDL_SCANCODE_LEFT))
            return -1;
        break;

    case VERTICAL:
        if(GetKeyDown(SDL_SCANCODE_W) || GetKeyDown(SDL_SCANCODE_UP))
            return -1;
        if(GetKeyDown(SDL_SCANCODE_S) || GetKeyDown(SDL_SCANCODE_DOWN))
            return 1;
        break;

    default:
        return 0;
        break;
    }
}