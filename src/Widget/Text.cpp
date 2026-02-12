#include "Text.h"
#include "../Camera/Camera.h"

Text::Text(std::string texture_id, const std::string &font_path, int font_size, const std::string &message_text, const SDL_Color &color)
{
    m_TextTextureID = texture_id;
    loadFont(font_path, font_size, message_text, color);
    TextureManager::GetInstance()->QueryTexture(m_TextTextureID, &m_TextRect.w, &m_TextRect.h);
}

void Text::display(int x, int y)
{
    Vector2D cam = Camera::GetInstance()->GetPosition();
    TextureManager::GetInstance()->Draw(m_TextTextureID, x+cam.X, y+cam.Y, m_TextRect.w, m_TextRect.h);
}

void Text::loadFont(const std::string &font_path, int font_size, const std::string &message_text, const SDL_Color &color)
{
    TTF_Font* font = TTF_OpenFont(font_path.c_str(), font_size);
    if(!font)
    {
        std::cerr << TTF_GetError();
        std::cerr << "failed to load font\n";
    }

    auto textSurface = TTF_RenderText_Solid(font, message_text.c_str(), color);
    if(!textSurface)
    {
        std::cerr << "failed to create text surface\n";
    }

    TextureManager::GetInstance()->CreateTextureFromSurface(m_TextTextureID, textSurface);

    SDL_FreeSurface(textSurface);
}
