#ifndef TILELAYER_H
#define TILELAYER_H

#include "Layer.h"
#include <string>
#include <vector>
#include <iostream>

struct Tileset
{
    int FirstID, LastID, NumRows, NumCols, TileCount, TileSize;
    std::string Name, Source;
};

// synonyme juste pour avoir a retappe plusieurs fois
using TilesetList = std::vector<Tileset>;
using TileMap = std::vector<std::vector<int>>;

class TileLayer : public Layer
{
public:
    TileLayer(int tilesize, int numrow, int numcol, TileMap tilemap, TilesetList tilesets);

    virtual void Render();
    virtual void Update();

    inline TileMap GetTilemap(){ return m_Tilemap; }


private:
    int m_TileSize;
    int m_NumRows, m_NumCols;
    TileMap m_Tilemap;
    TilesetList m_Tilesets;

};

#endif // TILELAYER_H