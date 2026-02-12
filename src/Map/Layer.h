#ifndef LAYER_H
#define LAYER_H

// la class est abstract pour tout ce qui sera afficher sur la map bg
class Layer
{
public:
    virtual void Render()=0;
    virtual void Update()=0;
};

#endif // LAYER_H