#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>

class TextureManager
{
public:
    static TextureManager* GetInstance() { return s_Instance = (s_Instance != nullptr)? s_Instance : new TextureManager(); }

    bool Load(std::string id, std::string filename);
    bool ParseTextures(std::string source);
    void Drop(std::string id);
    void Clean();

    // dessine une image entiere
    void Draw(std::string id, int x, int y, int width, int height, float scaleX=1, float scaleY=1, float scrollRatio=1.0f, SDL_RendererFlip flip=SDL_FLIP_NONE);
    // dessine une partie de l'image
    void DrawFrame(std::string id, int x, int y, int width, int height, int row, int frame, float scaleX=1, float scaleY=1, SDL_RendererFlip flip=SDL_FLIP_NONE);
    // dessine une tile sur l'ecran
    void DrawTile(std::string tilesetID, int tileSize, int x, int y, int row, int col, float scaleX=1, float scaleY=1, SDL_RendererFlip flip=SDL_FLIP_NONE);
    // on pogne la texture pis on la met dans une liste d'attente
    void QueryTexture(std::string id, int* width, int* height);
    // dessine un rectangle
    void DrawRect(int x, int y, int width, int height, float scaleX=1, float scaleY=1, uint8_t red=0, uint8_t green=0, uint8_t blue=0, uint8_t alpha=255);
    //cree une texture à partir d'une surface
    void CreateTextureFromSurface(std::string id, SDL_Surface* surface);

private:
    TextureManager(){}
    static TextureManager* s_Instance;
    std::map<std::string, SDL_Texture*> m_TextureMap;
};

#endif