#ifndef COLLISIONHANDLER_H
#define COLLISIONHANDLER_H

#include <SDL2/SDL.h>
#include <vector>
#include "../Map/TileLayer.h"
#include "../Map/GameMap.h"
#include "../Core/Engine.h"

class CollisionHandler
{
public:
    bool CheckCollision(SDL_Rect a, SDL_Rect b);
    bool MapCollision(SDL_Rect a);

    static CollisionHandler* GetInstance(){
        // si notre instance est null alors cree en un, sinon retourne l'instance deja creer.
        return s_Instance = (s_Instance != nullptr)? s_Instance : new CollisionHandler(); 
    }

private:
    CollisionHandler();
    TileMap m_CollisionTilemap;
    TileLayer* m_CollisionLayer;

    static CollisionHandler* s_Instance;

};

#endif // COLLISIONHANDLER_H