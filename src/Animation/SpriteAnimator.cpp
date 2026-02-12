#include "SpriteAnimator.h"
#include "../Graphics/TextureManager.h"

SpriteAnimator::SpriteAnimator(bool repeat) : Animator(repeat) {}

void SpriteAnimator::Draw(float x, float y, int spriteWidth, int spriteHeight, float scaleX, float scaleY, SDL_RendererFlip flip)
{
    TextureManager::GetInstance()->DrawFrame(m_TextureID, x, y, spriteWidth, spriteHeight, m_SpriteRow, m_CurrentFrame, scaleX, scaleY, flip);
}

void SpriteAnimator::Update(float dt)
{
    // le nombre de tick va être diviser par le speed de l'animation
    // mais ne dépassera jamais le nombre de frame maximum
    m_CurrentFrame = (SDL_GetTicks()/m_AnimSpeed)% m_FrameCount;
}

void SpriteAnimator::SetProps(std::string textureID, int spriteRow, int numFrame, int animSpeed)
{
    m_TextureID = textureID;
    m_SpriteRow = spriteRow;
    m_FrameCount = numFrame;
    m_AnimSpeed = animSpeed;
}