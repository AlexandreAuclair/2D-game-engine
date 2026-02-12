#ifndef SPRITEANIMATOR_H
#define SPRITEANIMATOR_H

#include "Animator.h"

class SpriteAnimator : public Animator
{

public:
    SpriteAnimator(bool repeat = true);
    
    virtual void Update(float dt);
    void Draw(float x, float y, int spriteWidth, int spriteHeight, float scaleX, float scaleY, SDL_RendererFlip flip=SDL_FLIP_NONE);
    void SetProps(std::string textureID, int spritRow, int frameCount, int animSpeed);

    int GetCurrentFrame() {return m_CurrentFrame; }

    int GetCurrSpriteRow() { return m_SpriteRow; }
    void SetSpriteRow(int row) {m_SpriteRow = row; }
    void IncreaseSpriteRow()  {m_SpriteRow++;}
    void DecrSpriteRow() {m_SpriteRow--;}

private:
    int m_SpriteRow, m_AnimSpeed, m_FrameCount;
    std::string m_TextureID;

};

#endif