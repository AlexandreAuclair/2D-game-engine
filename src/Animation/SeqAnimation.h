#ifndef SEQANIMATION_H
#define SEQANIMATION_H

#include <map>
#include <vector>

#include "Animator.h"

struct Sequence
{
    int Speed, FrameCount, Width, Height;
    std::vector<std::string> TextureIDs;
};

class SeqAnimation : public Animator
{
public:
    SeqAnimation(bool repeat = true);

    virtual void Update(float dt);
    void Parse(std::string source);
    void SetCurrentSeq(std::string seqID);
    void SetRepeat(bool repeat){ m_Repeat = repeat;}
    void Draw(float x, float y, float scaleX, float scaleY, SDL_RendererFlip flip = SDL_FLIP_NONE);

private:
    Sequence m_CurrentSeq;
    std::map<std::string, Sequence> m_SeqMap;
};

#endif