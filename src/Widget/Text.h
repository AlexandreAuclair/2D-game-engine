#ifndef TEXT_H
#define TEXT_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <iostream>

#include "../Graphics/TextureManager.h"

class Text
{
public:
    Text(std::string texture_id, const std::string &font_path, int font_size, const std::string &message_text, const SDL_Color &color);

    void display(int x, int y);

    void loadFont(const std::string &font_path, int font_size, const std::string &message_text, const SDL_Color &color);

private:
    std::string m_TextTextureID;
    SDL_Rect m_TextRect;

};

#endif // TEXT_H