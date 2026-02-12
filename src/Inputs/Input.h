#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include "../Physics/Vector2D.h"

enum MOUSEBTN {LEFT = 1, MIDDLE = 2, RIGHT = 3};
enum Axis {HORIZONTAL, VERTICAL};

// ceci est la classe controller qui va pogner tout les input de l'utilisateur et faire  
// la logique nécessaire pour renvoyer les réponse au model
class Input
{
public:
    static Input* GetInstance(){
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new Input(); 
    }

    // tous les evenements de l'application
    void Listen();
    // est-ce que touche clavier demander est appuyer?
    bool GetKeyDown(SDL_Scancode key) { return (m_KeyStates[key] == 1); }
    // on veut acceder a la position de la souris
    inline Vector2D GetMousePosition() { return m_MousePos; }
    // on veut l'etat de la souris selon le btn appuyer
    inline bool GetMouseButtonDown(MOUSEBTN btn) { return (m_MouseStates == btn); }

    //get l'axis de la direction
    int GetAxisKey(Axis axis);

private:
    Input();
    void KeyUpdate();
    void MouseMove();

    const Uint8* m_KeyStates;
    static Input* s_Instance;
    Vector2D m_MousePos;
    Uint32 m_MouseStates;
};

#endif // INPUT_H