#ifndef CAMERA_H
#define CAMERA_H

#include <SDL2/SDL.h>
#include "../Physics/Point.h"
#include "../Physics/Vector2D.h"

#ifndef SCREEN_WIDTH 
#define SCREEN_WIDTH 800
#endif
#ifndef SCREEN_HEIGHT
#define SCREEN_HEIGHT 592
#endif

class Camera
{
public:
    static Camera* GetInstance(){
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new Camera(); 
    }

    inline SDL_Rect GetViewBox() { return m_ViewBox; }
    inline Vector2D GetPosition() { return m_Position; }
    inline void setTarget(Point* target){ m_Target = target; }
    inline void setScale(int s){ scale = s; }

    void Update(float dt);

private:
    Camera(){m_ViewBox = {0,0,SCREEN_WIDTH, SCREEN_HEIGHT};}
    Point* m_Target;
    Vector2D m_Position;

    SDL_Rect m_ViewBox;
    int scale;

    static Camera* s_Instance;
};

#endif // CAMERA_H