#include "src/Core/Engine.h"
#include "src/Timer/Timer.h"



int main(int argc, char** argv)
{

    Engine::GetInstance()->Init();

    while(Engine::GetInstance()->IsRunning())
    {
        Engine::GetInstance()->Events(); // regarde tous ce qui c'est passe au niveau de l'utilisateur
        Engine::GetInstance()->Update(); // update la logic du programme 
        Engine::GetInstance()->Render(); // envoi l'information à l'ecran
        Timer::GetInstance()->Tick(); // calcule le prochain deltaTime pour que les chose soit pas figé sur le framerate
    }

    Engine::GetInstance()->Clean(); // ben oui c'est pas c# le garbage collector y doit être implemente

    return 0;
}